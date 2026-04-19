#include "OrderBook.hpp"
#include <iostream>

namespace ob {

void OrderBook::add(const OrderPtr& order) {
    if (order->side() == Side::Buy) {
        bids_[order->price()].push_back(order);
    } else {
        asks_[order->price()].push_back(order);
    }
}

void OrderBook::print() const {
    std::cout << "ASKS\n";
    for (const auto& pair : asks_) {
        double price = pair.first;
        const auto& queue = pair.second;
        std::uint32_t total = 0;
        for (const auto& order : queue) total += order->quantity();
        std::cout << price << " -> " << total << "\n";
    }
    std::cout << "BIDS\n";
    for (const auto& pair : bids_) {
        double price = pair.first;
        const auto& queue = pair.second;
        std::uint32_t total = 0;
        for (const auto& order : queue) total += order->quantity();
        std::cout << price << " -> " << total << "\n";
    }
}

}
        
