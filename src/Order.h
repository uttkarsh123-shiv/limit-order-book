#pragma once
#include <string>
#include <cstdint>

// ─────────────────────────────────────────────────────────────
// Fixed-point price type
//
// Prices are stored as int64_t in CENTS (hundredths of a dollar).
// Examples:
//   $151.50  →  15150
//   $2800.00 →  280000
//
// WHY NOT double:
//   150.10 + 0.20 == 150.30 is FALSE in IEEE 754 floating point.
//   Using double as a std::map key causes separate price levels
//   for prices that should be identical → wrong fills, wrong VWAP.
//   int64_t comparison is always exact.
// ─────────────────────────────────────────────────────────────
using Price = int64_t;

// Convert a human-readable dollar amount to fixed-point cents.
// e.g.  toPrice(151.50) == 15150
inline Price toPrice(double dollars) {
    return static_cast<Price>(dollars * 100.0 + 0.5); // +0.5 rounds correctly
}

// Convert fixed-point cents back to a double for display only.
// NEVER use this result as a map key or for equality comparison.
inline double toDouble(Price p) {
    return static_cast<double>(p) / 100.0;
}

// ─────────────────────────────────────────────────────────────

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
    Price       price;      // fixed-point cents — exact integer
    int         quantity;
    uint64_t    timestamp;
    bool        cancelled = false;

    Order(uint64_t id, Side side, const std::string& ticker,
          Price price, int quantity, uint64_t timestamp)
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
    Price       price;      // fixed-point cents — execution price
    int         quantity;
    uint64_t    timestamp;

    Trade(uint64_t tradeId, const std::string& ticker,
          uint64_t buyId, uint64_t sellId,
          Price price, int qty, uint64_t ts)
        : tradeId(tradeId), ticker(ticker),
          buyOrderId(buyId), sellOrderId(sellId),
          price(price), quantity(qty), timestamp(ts) {}
};
