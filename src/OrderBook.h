#pragma once
#include <map>
#include <queue>
#include <vector>
#include <functional>
#include <stdexcept>
#include "Order.h"

// OrderBook holds all resting bid and ask orders for a single ticker.
//
// Map key is Price (int64_t cents) — exact integer comparison.
// Using double as a map key would cause two prices that look equal
// (e.g. 150.10 + 0.20 vs 150.30) to land on different levels.
//
// Bids: sorted highest price first (std::greater<Price>)
// Asks: sorted lowest price first (default ascending)
// Within each price level, orders are FIFO — time priority.
class OrderBook {
public:
    void addOrder(const Order& order);

    bool hasBid() const;
    bool hasAsk() const;

    Order& bestBid();
    Order& bestAsk();

    void popBestBid();
    void popBestAsk();

    Order& getOrderRef(uint64_t id, Side side);

    // Returns fixed-point Price (int64_t cents)
    Price bestBidPrice() const;
    Price bestAskPrice() const;

    // Display only — returns double for printing, never use as key
    double midPrice()  const;
    double spread()    const;
    double spreadPct() const;

    void printDepth(int levels = 5) const;

private:
    // Key: Price (int64_t cents) — exact integer, no floating-point rounding
    std::map<Price, std::queue<Order>, std::greater<Price>> bids_;
    std::map<Price, std::queue<Order>>                      asks_;
};
