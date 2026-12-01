#pragma once
#include <vector>
#include <string>
#include <random>
#include <unordered_map>
#include "Order.h"

// A workload event: either place a new order or cancel an existing one
struct WorkloadEvent {
    enum class Type { PLACE, CANCEL } type;

    // Used when type == PLACE
    Side        side;
    std::string ticker;
    double      price;
    int         quantity;

    // Used when type == CANCEL
    uint64_t cancelId;

    // Convenience constructors
    static WorkloadEvent place(Side s, const std::string& t, double p, int q) {
        WorkloadEvent e;
        e.type     = Type::PLACE;
        e.side     = s;
        e.ticker   = t;
        e.price    = p;
        e.quantity = q;
        e.cancelId = 0;
        return e;
    }

    static WorkloadEvent cancel(uint64_t id) {
        WorkloadEvent e;
        e.type     = Type::CANCEL;
        e.cancelId = id;
        e.side     = Side::BUY;  // unused
        e.price    = 0.0;
        e.quantity = 0;
        return e;
    }
};

// OrderGenerator produces a deterministic synthetic workload of N events.
//
// Design (matches benchmark spec):
//   - Seed: std::mt19937(42)      → fully reproducible
//   - Tickers: AAPL, GOOG, MSFT, AMZN
//   - Price: random walk ±2.00 around a per-ticker reference price
//   - Side: 50/50 BUY/SELL
//   - Quantity: uniform [10, 500]
//   - Cancel rate: 20% — randomly targets a recently placed resting order
//
// Generation is separated from execution so generation time is
// excluded from the matching-engine benchmark.
class OrderGenerator {
public:
    explicit OrderGenerator(uint32_t seed = 42);

    // Generate exactly numOrders PLACE events plus cancel events (~20% extra).
    // Returns the full workload vector ready to be replayed by the benchmark.
    std::vector<WorkloadEvent> generate(int numOrders = 100'000);

private:
    std::mt19937 rng_;

    const std::vector<std::string> tickers_      = {"AAPL", "GOOG", "MSFT", "AMZN"};
    const std::vector<double>      basePrices_   = {150.0, 2800.0, 300.0, 3400.0};

    // Tracks last price per ticker for random walk
    std::unordered_map<std::string, double> lastPrice_;

    // Pool of placed order IDs available for cancellation
    std::vector<uint64_t> restingIds_;
    uint64_t              nextId_ = 1;

    double nextPrice(const std::string& ticker);
};
