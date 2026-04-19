#pragma once

#include "OrderBook.hpp"

namespace ob {

class MatchingEngine {
public:
    void submit(OrderBook& book, const OrderBook::OrderPtr& incoming);

private:
    void matchBuy(OrderBook& book, const OrderBook::OrderPtr& incoming);
    void matchSell(OrderBook& book, const OrderBook::OrderPtr& incoming);
};

}