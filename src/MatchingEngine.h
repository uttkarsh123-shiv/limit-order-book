#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <cstdint>
#include "Order.h"
#include "OrderBook.h"

// MatchingEngine routes incoming orders to the correct OrderBook
// and runs the price-time priority match loop.
class MatchingEngine {
public:
    // Place a new order; returns all trades generated
    std::vector<Trade> placeOrder(Side side, const std::string& ticker,
                                  double price, int quantity);

    // Cancel a resting order by ID — returns true if found and cancelled
    bool cancelOrder(uint64_t orderId);

    // Print depth for every active ticker
    void printAllBooks() const;

    uint64_t getLastOrderId() const { return nextOrderId_ - 1; }

private:
    uint64_t nextOrderId_ = 1;
    uint64_t nextTradeId_ = 1;
    uint64_t timestamp_   = 0;

    std::unordered_map<std::string, OrderBook> books_;

    // O(1) lookup: orderId -> pointer to the Order sitting in the book
    std::unordered_map<uint64_t, Order*> orderIndex_;

    std::vector<Trade> match(Order& incoming, OrderBook& book);
};
