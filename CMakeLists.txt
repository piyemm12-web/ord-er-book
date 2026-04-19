cmake_minimum_required(VERSION 3.5)
project(OrderBookEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(orderbook
    src/main.cpp
    src/OrderBook.cpp
    src/MatchingEngine.cpp
)

target_include_directories(orderbook PRIVATE include)