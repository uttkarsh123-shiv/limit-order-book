#pragma once
#include <string>
#include <cstdint>

// Side of the order: buy or sell
enum class Side {
    BUY,
    SELL
};

// Represents a single limit order placed by a participant
struct Order {
    uint64_t    id;        // unique order identifier
    Side        side;      // BUY or SELL
    std::string ticker;    // stock symbol e.g. "AAPL"
    double      price;     // limit price
    int         quantity;  // number of shares
    uint64_t    timestamp; // sequence counter for time priority

    Order(uint64_t id, Side side, const std::string& ticker,
          double price, int quantity, uint64_t timestamp)
        : id(id), side(side), ticker(ticker),
          price(price), quantity(quantity), timestamp(timestamp) {}
};
