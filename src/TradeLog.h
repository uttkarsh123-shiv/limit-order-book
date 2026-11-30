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

    // Total shares traded for a ticker
    int totalVolume(const std::string& ticker) const;

    // Highest trade price for a ticker
    double highPrice(const std::string& ticker) const;

    // Lowest trade price for a ticker
    double lowPrice(const std::string& ticker) const;

    // Number of trades for a ticker
    int tradeCount(const std::string& ticker) const;

    // Print a full summary for a ticker: count, volume, high, low, VWAP
    void printStats(const std::string& ticker) const;

    // Print stats for every ticker seen in the log
    void printAllStats() const;

    // Total number of trades recorded
    int size() const { return static_cast<int>(trades_.size()); }

private:
    std::vector<Trade> trades_;
};
