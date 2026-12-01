#include "OrderGenerator.h"
#include <algorithm>
#include <stdexcept>

OrderGenerator::OrderGenerator(uint32_t seed) : rng_(seed) {
    // Initialize reference prices per ticker
    for (size_t i = 0; i < tickers_.size(); ++i)
        lastPrice_[tickers_[i]] = basePrices_[i];
}

// Random walk: price drifts ±step each order.
// Clamps to 1.0 minimum to avoid negative/zero prices.
double OrderGenerator::nextPrice(const std::string& ticker) {
    std::uniform_real_distribution<double> step(-2.0, 2.0);
    double newPrice = lastPrice_[ticker] + step(rng_);
    if (newPrice < 1.0) newPrice = 1.0;
    lastPrice_[ticker] = newPrice;
    return newPrice;
}

// Generate the full workload.
// Steps per spec:
//   1. For each of numOrders iterations, decide: PLACE or CANCEL
//   2. CANCEL probability = 20% if there are resting orders to cancel
//   3. PLACE: pick ticker, side, price (random walk), quantity
//   4. Store event — generation time is NOT part of the benchmark
std::vector<WorkloadEvent> OrderGenerator::generate(int numOrders) {
    std::vector<WorkloadEvent> workload;
    workload.reserve(static_cast<size_t>(numOrders * 1.25)); // extra room for cancels

    std::uniform_int_distribution<int>    tickerDist(0, static_cast<int>(tickers_.size()) - 1);
    std::uniform_int_distribution<int>    qtyDist(10, 500);
    std::uniform_real_distribution<double> sideDist(0.0, 1.0);
    std::uniform_real_distribution<double> cancelDist(0.0, 1.0);

    for (int i = 0; i < numOrders; ++i) {

        // 20% chance to cancel a resting order (spec step 2)
        if (!restingIds_.empty() && cancelDist(rng_) < 0.20) {
            // Pick a random resting order to cancel
            std::uniform_int_distribution<size_t> idxDist(0, restingIds_.size() - 1);
            size_t idx = idxDist(rng_);
            uint64_t cancelTarget = restingIds_[idx];
            restingIds_.erase(restingIds_.begin() + static_cast<long>(idx));
            workload.push_back(WorkloadEvent::cancel(cancelTarget));
        }

        // Place a new order (spec step 3)
        const std::string& ticker = tickers_[tickerDist(rng_)];
        double price    = nextPrice(ticker);
        Side   side     = (sideDist(rng_) >= 0.5) ? Side::BUY : Side::SELL;
        int    quantity = qtyDist(rng_);

        uint64_t id = nextId_++;
        workload.push_back(WorkloadEvent::place(side, ticker, price, quantity));

        // Track this order as potentially resting (may or may not match)
        // We track all placed IDs; cancels target from this pool
        restingIds_.push_back(id);

        // Keep the resting pool bounded to avoid O(n) cancel search
        if (restingIds_.size() > 1000)
            restingIds_.erase(restingIds_.begin());
    }

    return workload;
}
