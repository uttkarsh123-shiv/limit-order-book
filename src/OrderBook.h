#pragma once
#include <map>
#include <queue>
#include <vector>
#include <functional>
#include <stdexcept>
#include "Order.h"

// OrderBook holds all resting bid and ask orders for a single ticker.
// Bids: sorted highest price first (std::greater)
// Asks: sorted lowest price first (default)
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

    // Returns a stable reference to the order with given id on the given side.
    // Used by MatchingEngine to build the O(1) cancel index.
    Order& getOrderRef(uint64_t id, Side side);

    // Price-only helpers — used by display layer for spread/mid calculation
    double bestBidPrice() const;
    double bestAskPrice() const;

    // Mid-price = (bestBid + bestAsk) / 2
    double midPrice() const;

    // Spread = bestAsk - bestBid
    double spread() const;

    // Spread as percentage of mid price
    double spreadPct() const;

    void printDepth(int levels = 5) const;

private:
    std::map<double, std::queue<Order>, std::greater<double>> bids_;
    std::map<double, std::queue<Order>>                       asks_;
};
