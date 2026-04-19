#include "MatchingEngine.hpp"
#include <memory>

using namespace ob;

int main() {
    OrderBook book;
    MatchingEngine engine;

    engine.submit(book, std::make_shared<Order>(1, Side::Sell, 101.0, 50));
    engine.submit(book, std::make_shared<Order>(2, Side::Sell, 102.0, 40));
    engine.submit(book, std::make_shared<Order>(3, Side::Buy, 102.0, 60));

    book.print();
    return 0;
}