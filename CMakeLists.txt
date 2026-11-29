cmake_minimum_required(VERSION 3.16)
project(limit_order_book VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/OrderBook.cpp
    src/MatchingEngine.cpp
    src/TradeLog.cpp
)

add_executable(limit_order_book ${SOURCES})
target_include_directories(limit_order_book PRIVATE src)
