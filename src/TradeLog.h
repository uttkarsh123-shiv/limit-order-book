#pragma once
#include <vector>
#include <string>
#include "Order.h"

// TradeLog is an append-only record of every fill.
// Prices stored as fixed-point int64_t cents.
// VWAP and stats return double for display only.
class TradeLog {
public:
    void record(const Trade& trade);
    void recordAll(const std::vector<Trade>& trades);

    void printAll() const;
    void printTicker(const std::string& ticker) const;

    // All return double — display/stats only, never used as keys
    double vwap(const std::string& ticker) const;
    int    totalVolume(const std::string& ticker) const;
    double highPrice(const std::string& ticker) const;
    double lowPrice(const std::string& ticker) const;
    int    tradeCount(const std::string& ticker) const;

    void printStats(const std::string& ticker) const;
    void printAllStats() const;

    int size() const { return static_cast<int>(trades_.size()); }

private:
    std::vector<Trade> trades_;
};
