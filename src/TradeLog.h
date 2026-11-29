#pragma once
#include <vector>
#include <string>
#include "Order.h"

// TradeLog is an append-only record of every fill that occurred.
// It supports per-ticker filtering and VWAP calculation.
class TradeLog {
public:
    // Append a single trade
    void record(const Trade& trade);

    // Append a batch of trades (returned from placeOrder)
    void recordAll(const std::vector<Trade>& trades);

    // Print all trades in arrival order
    void printAll() const;

    // Print only trades for a given ticker
    void printTicker(const std::string& ticker) const;

    // Volume-weighted average price for a ticker
    // Returns 0.0 if no trades exist for that ticker
    double vwap(const std::string& ticker) const;

    // Total number of trades recorded
    int size() const { return static_cast<int>(trades_.size()); }

private:
    std::vector<Trade> trades_;
};
