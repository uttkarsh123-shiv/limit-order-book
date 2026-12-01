#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <cstdint>
#include "Order.h"
#include "OrderBook.h"

class MatchingEngine {
public:
    // Price parameter accepts fixed-point cents (use toPrice() to convert)
    std::vector<Trade> placeOrder(Side side, const std::string& ticker,
                                  Price price, int quantity);

    bool cancelOrder(uint64_t orderId);

    void printAllBooks() const;

    uint64_t getLastOrderId() const { return nextOrderId_ - 1; }

private:
    uint64_t nextOrderId_ = 1;
    uint64_t nextTradeId_ = 1;
    uint64_t timestamp_   = 0;

    std::unordered_map<std::string, OrderBook> books_;
    std::unordered_map<uint64_t, Order*>       orderIndex_;

    std::vector<Trade> match(Order& incoming, OrderBook& book);
};
