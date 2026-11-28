#pragma once
#include <map>
#include <queue>
#include <vector>
#include <functional>
#include "Order.h"

// OrderBook holds all resting bid and ask orders for a single ticker.
// Bids: sorted highest price first (std::greater)
// Asks: sorted lowest price first (default)
// Within each price level, orders are FIFO (std::queue) — time priority.
class OrderBook {
public:
    void addOrder(const Order& order);

    bool hasBid() const;
    bool hasAsk() const;

    Order& bestBid();
    Order& bestAsk();

    void popBestBid();
    void popBestAsk();

    void printDepth(int levels = 5) const;

private:
    // price -> queue of orders at that price (FIFO)
    std::map<double, std::queue<Order>, std::greater<double>> bids_;
    std::map<double, std::queue<Order>>                       asks_;
};
