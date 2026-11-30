#include <iostream>
#include <iomanip>
#include <vector>
#include "MatchingEngine.h"
#include "TradeLog.h"

int main() {
    MatchingEngine engine;
    TradeLog       log;

    std::cout << "=== Limit Order Book Simulator ===\n\n";

    // ---- AAPL: build a book with depth ----
    std::cout << "-- Building AAPL order book --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", 152.00, 100));
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", 151.50, 200));
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", 151.00, 150));
    log.recordAll(engine.placeOrder(Side::BUY,  "AAPL", 149.00, 100));
    log.recordAll(engine.placeOrder(Side::BUY,  "AAPL", 149.50, 300));
    log.recordAll(engine.placeOrder(Side::BUY,  "AAPL", 150.00, 200));

    std::cout << "\n-- AAPL book (before crossing) --\n";
    engine.printAllBooks();

    // ---- Cancel best ask, then cross ----
    std::cout << "\n-- Cancel order id=3 (AAPL SELL 151.00 x 150) --\n";
    std::cout << "  cancelOrder(3): "
              << (engine.cancelOrder(3) ? "SUCCESS" : "NOT FOUND") << "\n";

    std::cout << "\n-- Crossing BUY: AAPL 151.50 x 250 --\n";
    auto t1 = engine.placeOrder(Side::BUY, "AAPL", 151.50, 250);
    log.recordAll(t1);
    for (auto& t : t1)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << t.price
                  << "  qty=" << t.quantity << "\n";

    // ---- More AAPL trades to enrich stats ----
    std::cout << "\n-- Additional AAPL crosses --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", 149.50, 50));  // hits resting bid
    auto t2 = engine.placeOrder(Side::SELL, "AAPL", 149.50, 50);
    log.recordAll(t2);
    for (auto& t : t2)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << t.price
                  << "  qty=" << t.quantity << "\n";

    // ---- GOOG ----
    std::cout << "\n-- Building and crossing GOOG --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "GOOG", 2800.00,  50));
    log.recordAll(engine.placeOrder(Side::SELL, "GOOG", 2805.00, 100));
    log.recordAll(engine.placeOrder(Side::BUY,  "GOOG", 2795.00,  30));
    auto t3 = engine.placeOrder(Side::BUY, "GOOG", 2800.00, 60);
    log.recordAll(t3);
    for (auto& t : t3)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << t.price
                  << "  qty=" << t.quantity << "\n";
    auto t4 = engine.placeOrder(Side::BUY, "GOOG", 2810.00, 120);
    log.recordAll(t4);
    for (auto& t : t4)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << t.price
                  << "  qty=" << t.quantity << "\n";

    // ---- Final state ----
    std::cout << "\n=== Final Order Books ===\n";
    engine.printAllBooks();

    std::cout << "\n=== Full Trade History ===\n";
    log.printAll();

    std::cout << "\n=== Per-Ticker Statistics ===\n";
    log.printAllStats();

    std::cout << "\nDone.\n";
    return 0;
}
