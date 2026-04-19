#include "MatchingEngine.hpp"
#include <algorithm>
#include <iostream>

namespace ob {

void MatchingEngine::submit(OrderBook& book,
                            const OrderBook::OrderPtr& incoming) {
    if (incoming->side() == Side::Buy) {
        matchBuy(book, incoming);
    } else {
        matchSell(book, incoming);
    }

    if (!incoming->filled()) {
        book.add(incoming);
    }
}

void MatchingEngine::matchBuy(OrderBook& book,
                              const OrderBook::OrderPtr& incoming) {
    auto& asks = book.asks();

    while (!asks.empty() && !incoming->filled()) {
        auto bestAsk = asks.begin();
        if (incoming->price() < bestAsk->first) break;

        auto& resting = bestAsk->second.front();
        auto traded = std::min(incoming->quantity(), resting->quantity());

        incoming->reduce(traded);
        resting->reduce(traded);

        std::cout << "TRADE " << traded << " @ " << resting->price() << '\n';

        if (resting->filled()) {
            bestAsk->second.pop_front();
            if (bestAsk->second.empty()) asks.erase(bestAsk);
        }
    }
}

void MatchingEngine::matchSell(OrderBook& book,
                               const OrderBook::OrderPtr& incoming) {
    auto& bids = book.bids();

    while (!bids.empty() && !incoming->filled()) {
        auto bestBid = bids.begin();
        if (incoming->price() > bestBid->first) break;

        auto& resting = bestBid->second.front();
        auto traded = std::min(incoming->quantity(), resting->quantity());

        incoming->reduce(traded);
        resting->reduce(traded);

        std::cout << "TRADE " << traded << " @ " << resting->price() << '\n';

        if (resting->filled()) {
            bestBid->second.pop_front();
            if (bestBid->second.empty()) bids.erase(bestBid);
        }
    }
}

}    