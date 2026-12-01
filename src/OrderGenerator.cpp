#include "OrderGenerator.h"
#include <algorithm>

OrderGenerator::OrderGenerator(uint32_t seed) : rng_(seed) {
    for (size_t i = 0; i < tickers_.size(); ++i)
        lastPrice_[tickers_[i]] = basePrices_[i];
}

// Random walk in cents — avoids floating-point accumulation entirely
Price OrderGenerator::nextPrice(const std::string& ticker) {
    std::uniform_int_distribution<int64_t> step(-200, 200); // ±$2.00 in cents
    Price newPrice = lastPrice_[ticker] + step(rng_);
    if (newPrice < 100) newPrice = 100; // minimum $1.00
    lastPrice_[ticker] = newPrice;
    return newPrice;
}

std::vector<WorkloadEvent> OrderGenerator::generate(int numOrders) {
    std::vector<WorkloadEvent> workload;
    workload.reserve(static_cast<size_t>(numOrders * 1.25));

    std::uniform_int_distribution<int>    tickerDist(0, static_cast<int>(tickers_.size()) - 1);
    std::uniform_int_distribution<int>    qtyDist(10, 500);
    std::uniform_real_distribution<double> sideDist(0.0, 1.0);
    std::uniform_real_distribution<double> cancelDist(0.0, 1.0);

    for (int i = 0; i < numOrders; ++i) {
        // 20% chance to cancel a resting order
        if (!restingIds_.empty() && cancelDist(rng_) < 0.20) {
            std::uniform_int_distribution<size_t> idxDist(0, restingIds_.size() - 1);
            size_t idx = idxDist(rng_);
            uint64_t cancelTarget = restingIds_[idx];
            restingIds_.erase(restingIds_.begin() + static_cast<long>(idx));
            workload.push_back(WorkloadEvent::cancel(cancelTarget));
        }

        const std::string& ticker = tickers_[tickerDist(rng_)];
        Price  price    = nextPrice(ticker);  // fixed-point cents
        Side   side     = (sideDist(rng_) >= 0.5) ? Side::BUY : Side::SELL;
        int    quantity = qtyDist(rng_);

        uint64_t id = nextId_++;
        workload.push_back(WorkloadEvent::place(side, ticker, price, quantity));
        restingIds_.push_back(id);

        if (restingIds_.size() > 1000)
            restingIds_.erase(restingIds_.begin());
    }

    return workload;
}
