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
    uint64_t    id;
    Side        side;
    std::string ticker;
    double      price;
    int         quantity;
    uint64_t    timestamp;
    bool        cancelled = false; // marked true when cancel() is called

    Order(uint64_t id, Side side, const std::string& ticker,
          double price, int quantity, uint64_t timestamp)
        : id(id), side(side), ticker(ticker),
          price(price), quantity(quantity), timestamp(timestamp),
          cancelled(false) {}
};

// Represents a completed fill between a buyer and a seller
struct Trade {
    uint64_t    tradeId;
    std::string ticker;
    uint64_t    buyOrderId;
    uint64_t    sellOrderId;
    double      price;
    int         quantity;
    uint64_t    timestamp;

    Trade(uint64_t tradeId, const std::string& ticker,
          uint64_t buyId, uint64_t sellId,
          double price, int qty, uint64_t ts)
        : tradeId(tradeId), ticker(ticker),
          buyOrderId(buyId), sellOrderId(sellId),
          price(price), quantity(qty), timestamp(ts) {}
};
