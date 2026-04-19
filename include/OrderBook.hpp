#pragma once

#include "Order.hpp"
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <memory>

namespace ob {

class OrderBook {
public:
    using OrderPtr = std::shared_ptr<Order>;
    using Level = std::deque<OrderPtr>;
    using BidBook = std::map<double, Level, std::greater<double>>;
    using AskBook = std::map<double, Level>;

    void add(const OrderPtr& order);
    void print() const;

    BidBook& bids() noexcept { return bids_; }
    AskBook& asks() noexcept { return asks_; }

private:
    BidBook bids_;
    AskBook asks_;
};

}