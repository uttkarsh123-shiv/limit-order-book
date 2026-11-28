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

// Represents a completed fill between a buyer and a seller
struct Trade {
    uint64_t    tradeId;
    std::string ticker;
    uint64_t    buyOrderId;
    uint64_t    sellOrderId;
    double      price;     // price at which the trade executed
    int         quantity;  // shares exchanged
    uint64_t    timestamp;

    Trade(uint64_t tradeId, const std::string& ticker,
          uint64_t buyId, uint64_t sellId,
          double price, int qty, uint64_t ts)
        : tradeId(tradeId), ticker(ticker),
          buyOrderId(buyId), sellOrderId(sellId),
          price(price), quantity(qty), timestamp(ts) {}
};
