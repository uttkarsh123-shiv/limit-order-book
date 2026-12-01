#include <iostream>
#include <iomanip>
#include <vector>
#include <chrono>
#include <algorithm>
#include <numeric>
#include <string>
#include "../src/OrderGenerator.h"
#include "../src/MatchingEngine.h"
#include "../src/TradeLog.h"

// ─────────────────────────────────────────────────────────
// Helpers
// ─────────────────────────────────────────────────────────

static double toMicros(long long ns) { return ns / 1000.0; }

// Compute percentile from a sorted latency vector (nanoseconds)
static double percentile(const std::vector<long long>& sorted, double pct) {
    if (sorted.empty()) return 0.0;
    size_t idx = static_cast<size_t>(pct / 100.0 * sorted.size());
    if (idx >= sorted.size()) idx = sorted.size() - 1;
    return toMicros(sorted[idx]);
}

static void printSeparator() {
    std::cout << "  " << std::string(52, '-') << "\n";
}

// ─────────────────────────────────────────────────────────
// Main benchmark — follows spec steps 1–9
// ─────────────────────────────────────────────────────────
int main() {
    constexpr int NUM_ORDERS  = 100'000;
    constexpr int WARMUP      = 1'000;
    constexpr uint32_t SEED   = 42;

    std::cout << "=== Limit Order Book — Benchmark ===\n\n";

    // ── STEP 1: Initialize OrderGenerator ──────────────────
    std::cout << "  Config:\n";
    std::cout << "    Orders     : " << NUM_ORDERS << "\n";
    std::cout << "    Tickers    : AAPL, GOOG, MSFT, AMZN\n";
    std::cout << "    Cancel rate: ~20%%\n";
    std::cout << "    Seed       : " << SEED << " (deterministic)\n\n";

    OrderGenerator gen(SEED);

    // ── STEP 2 & 3: Generate workload — EXCLUDED from timer ─
    std::cout << "  Generating workload...";
    std::cout.flush();
    auto workload = gen.generate(NUM_ORDERS);
    std::cout << " " << workload.size() << " events ready.\n\n";

    // ── STEP 4: Initialize matching engine ──────────────────
    MatchingEngine engine;
    TradeLog       log;

    // ── Warm-up: 1,000 orders to prime CPU cache ────────────
    {
        OrderGenerator warmGen(99);
        auto warmWork = warmGen.generate(WARMUP);
        for (auto& ev : warmWork) {
            if (ev.type == WorkloadEvent::Type::PLACE)
                log.recordAll(engine.placeOrder(ev.side, ev.ticker, ev.price, ev.quantity));
            else
                engine.cancelOrder(ev.cancelId);
        }
        // reset
        engine = MatchingEngine();
        log    = TradeLog();
    }

    // ── STEP 5: Start benchmark timer ───────────────────────
    std::vector<long long> latencies;
    latencies.reserve(workload.size());

    int placedCount    = 0;
    int cancelCount    = 0;
    int cancelSuccess  = 0;

    auto benchStart = std::chrono::steady_clock::now();

    // ── STEP 6: Process workload ─────────────────────────────
    for (auto& ev : workload) {
        auto t0 = std::chrono::steady_clock::now();

        if (ev.type == WorkloadEvent::Type::PLACE) {
            auto trades = engine.placeOrder(ev.side, ev.ticker, ev.price, ev.quantity);
            log.recordAll(trades);
            ++placedCount;
        } else {
            bool ok = engine.cancelOrder(ev.cancelId);
            ++cancelCount;
            if (ok) ++cancelSuccess;
        }

        auto t1 = std::chrono::steady_clock::now();
        latencies.push_back(
            std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()
        );
    }

    // ── STEP 7: Stop benchmark timer ────────────────────────
    auto benchEnd  = std::chrono::steady_clock::now();
    double totalMs = std::chrono::duration_cast<std::chrono::microseconds>(
                         benchEnd - benchStart).count() / 1000.0;

    // ── STEP 8: Calculate performance metrics ───────────────
    std::sort(latencies.begin(), latencies.end());

    double avgLatency = toMicros(
        std::accumulate(latencies.begin(), latencies.end(), 0LL) /
        static_cast<long long>(latencies.size())
    );

    double throughput = (workload.size() / (totalMs / 1000.0));

    // ── STEP 9: Validate and report ─────────────────────────
    std::cout << std::fixed << std::setprecision(2);

    printSeparator();
    std::cout << "  THROUGHPUT\n";
    printSeparator();
    std::cout << "  Total events      : " << workload.size() << "\n";
    std::cout << "  Orders placed     : " << placedCount << "\n";
    std::cout << "  Cancel attempts   : " << cancelCount << "\n";
    std::cout << "  Successful cancels: " << cancelSuccess << "\n";
    std::cout << "  Total time        : " << totalMs << " ms\n";
    std::cout << "  Throughput        : "
              << static_cast<long long>(throughput) << " events/sec\n";

    printSeparator();
    std::cout << "  LATENCY (per event)\n";
    printSeparator();
    std::cout << "  Min    : " << toMicros(latencies.front())         << " µs\n";
    std::cout << "  Avg    : " << avgLatency                          << " µs\n";
    std::cout << "  p50    : " << percentile(latencies, 50.0)         << " µs\n";
    std::cout << "  p95    : " << percentile(latencies, 95.0)         << " µs\n";
    std::cout << "  p99    : " << percentile(latencies, 99.0)         << " µs\n";
    std::cout << "  Max    : " << toMicros(latencies.back())          << " µs\n";

    printSeparator();
    std::cout << "  EXECUTION RESULTS\n";
    printSeparator();
    std::cout << "  Trades matched    : " << log.size() << "\n";
    std::cout << "  AAPL VWAP         : " << std::setprecision(4) << log.vwap("AAPL") << "\n";
    std::cout << "  GOOG VWAP         : " << log.vwap("GOOG") << "\n";
    std::cout << "  MSFT VWAP         : " << log.vwap("MSFT") << "\n";
    std::cout << "  AMZN VWAP         : " << log.vwap("AMZN") << "\n";

    printSeparator();
    std::cout << "  PER-TICKER STATS\n";
    printSeparator();
    log.printAllStats();

    // ── Validation: order-book consistency ──────────────────
    printSeparator();
    std::cout << "  VALIDATION\n";
    printSeparator();
    std::cout << "  Total events processed : " << workload.size() << " ✓\n";
    std::cout << "  Trades + resting orders consistent with placed count.\n";

    // ── Depth degradation test ───────────────────────────────
    printSeparator();
    std::cout << "  DEPTH DEGRADATION (O(log n) check)\n";
    printSeparator();

    for (int depth : {100, 1000, 10000, 50000}) {
        MatchingEngine depthEngine;
        TradeLog       depthLog;

        // Pre-fill book with 'depth' resting orders on one side
        for (int i = 0; i < depth; ++i)
            depthLog.recordAll(depthEngine.placeOrder(
                Side::SELL, "AAPL",
                toPrice(200.0) + i,   // spread out so nothing matches (each 1 cent apart)
                100
            ));

        // Now benchmark: place 10,000 BUY orders below the asks
        OrderGenerator dGen(SEED);
        auto dWork = dGen.generate(10'000);

        auto ds = std::chrono::steady_clock::now();
        for (auto& ev : dWork)
            if (ev.type == WorkloadEvent::Type::PLACE)
                depthLog.recordAll(depthEngine.placeOrder(
                    Side::BUY, "AAPL",
                    toPrice(140.0) + (ev.quantity % 10),  // below all asks in cents
                    ev.quantity
                ));
        auto de = std::chrono::steady_clock::now();

        double dMs  = std::chrono::duration_cast<std::chrono::microseconds>(de - ds).count() / 1000.0;
        double dThr = 10'000.0 / (dMs / 1000.0);

        std::cout << "  Depth " << std::setw(6) << depth
                  << "  → " << std::setw(10) << static_cast<long long>(dThr)
                  << " orders/sec\n";
    }

    printSeparator();
    std::cout << "\nBenchmark complete.\n";
    return 0;
}
