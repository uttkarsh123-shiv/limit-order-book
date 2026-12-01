#include <iostream>
#include <iomanip>
#include <vector>
#include "MatchingEngine.h"
#include "TradeLog.h"

int main() {
    MatchingEngine engine;
    TradeLog       log;

    std::cout << "=== Limit Order Book Simulator ===\n\n";

    // ---- AAPL resting orders (prices in fixed-point cents via toPrice()) ----
    std::cout << "-- Building AAPL order book --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", toPrice(152.00), 100));
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", toPrice(151.50), 200));
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", toPrice(151.00), 150));
    log.recordAll(engine.placeOrder(Side::BUY,  "AAPL", toPrice(149.00), 100));
    log.recordAll(engine.placeOrder(Side::BUY,  "AAPL", toPrice(149.50), 300));
    log.recordAll(engine.placeOrder(Side::BUY,  "AAPL", toPrice(150.00), 200));

    std::cout << "\n-- AAPL book (before crossing) --\n";
    engine.printAllBooks();

    std::cout << "\n-- Cancel order id=3 (AAPL SELL 151.00 x 150) --\n";
    std::cout << "  cancelOrder(3): "
              << (engine.cancelOrder(3) ? "SUCCESS" : "NOT FOUND") << "\n";

    std::cout << "\n-- Crossing BUY: AAPL 151.50 x 250 --\n";
    auto t1 = engine.placeOrder(Side::BUY, "AAPL", toPrice(151.50), 250);
    log.recordAll(t1);
    for (auto& t : t1)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << toDouble(t.price)
                  << "  qty=" << t.quantity << "\n";

    std::cout << "\n-- Additional AAPL crosses --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", toPrice(149.50), 50));
    auto t2 = engine.placeOrder(Side::SELL, "AAPL", toPrice(149.50), 50);
    log.recordAll(t2);
    for (auto& t : t2)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << toDouble(t.price)
                  << "  qty=" << t.quantity << "\n";

    std::cout << "\n-- Building and crossing GOOG --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "GOOG", toPrice(2800.00),  50));
    log.recordAll(engine.placeOrder(Side::SELL, "GOOG", toPrice(2805.00), 100));
    log.recordAll(engine.placeOrder(Side::BUY,  "GOOG", toPrice(2795.00),  30));
    auto t3 = engine.placeOrder(Side::BUY, "GOOG", toPrice(2800.00), 60);
    log.recordAll(t3);
    for (auto& t : t3)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << toDouble(t.price)
                  << "  qty=" << t.quantity << "\n";
    auto t4 = engine.placeOrder(Side::BUY, "GOOG", toPrice(2810.00), 120);
    log.recordAll(t4);
    for (auto& t : t4)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << "  price=" << std::fixed << std::setprecision(2) << toDouble(t.price)
                  << "  qty=" << t.quantity << "\n";

    std::cout << "\n=== Final Order Books ===\n";
    engine.printAllBooks();

    std::cout << "\n=== Full Trade History ===\n";
    log.printAll();

    std::cout << "\n=== Per-Ticker Statistics ===\n";
    log.printAllStats();

    std::cout << "\nDone.\n";
    return 0;
}
