#pragma once
#include <cstdint>

namespace ob {

enum class Side { Buy, Sell };

class Order {
public:
    Order(std::uint64_t id, Side side, double price, std::uint32_t qty)
        : id_(id), side_(side), price_(price), qty_(qty) {}

    std::uint64_t id() const noexcept { return id_; }
    Side side() const noexcept { return side_; }
    double price() const noexcept { return price_; }
    std::uint32_t quantity() const noexcept { return qty_; }

    void reduce(std::uint32_t traded) noexcept { qty_ -= traded; }
    bool filled() const noexcept { return qty_ == 0; }

private:
    std::uint64_t id_;
    Side side_;
    double price_;
    std::uint32_t qty_;
};

}