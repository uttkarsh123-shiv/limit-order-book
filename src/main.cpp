#include <iostream>
#include <iomanip>
#include <vector>
#include "MatchingEngine.h"
#include "TradeLog.h"

int main() {
    MatchingEngine engine;
    TradeLog       log;

    std::cout << "=== Limit Order Book Simulator ===\n\n";

    // ---- AAPL resting orders ----
    std::cout << "-- Placing resting SELL orders for AAPL --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", 152.00, 100));
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", 151.50, 200));
    log.recordAll(engine.placeOrder(Side::SELL, "AAPL", 151.00, 150));

    std::cout << "-- Placing resting BUY orders for AAPL --\n";
    log.recordAll(engine.placeOrder(Side::BUY, "AAPL", 149.00, 100));
    log.recordAll(engine.placeOrder(Side::BUY, "AAPL", 149.50, 300));
    log.recordAll(engine.placeOrder(Side::BUY, "AAPL", 150.00, 200));

    std::cout << "\n-- AAPL book before crossing --\n";
    engine.printAllBooks();

    // ---- Cancel best ask ----
    std::cout << "\n-- Cancelling order id=3 (AAPL SELL 151.00 x 150) --\n";
    bool ok = engine.cancelOrder(3);
    std::cout << "  cancelOrder(3): " << (ok ? "SUCCESS" : "NOT FOUND") << "\n";

    // ---- Crossing order ----
    std::cout << "\n-- Crossing BUY: AAPL price=151.50, qty=250 --\n";
    auto t1 = engine.placeOrder(Side::BUY, "AAPL", 151.50, 250);
    log.recordAll(t1);
    for (auto& t : t1)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << " price=" << std::fixed << std::setprecision(2) << t.price
                  << " qty=" << t.quantity << "\n";

    // ---- GOOG orders ----
    std::cout << "\n-- Placing orders for GOOG --\n";
    log.recordAll(engine.placeOrder(Side::SELL, "GOOG", 2800.00, 50));
    log.recordAll(engine.placeOrder(Side::BUY,  "GOOG", 2795.00, 30));
    auto t2 = engine.placeOrder(Side::BUY, "GOOG", 2800.00, 60);
    log.recordAll(t2);
    for (auto& t : t2)
        std::cout << "  TRADE #" << t.tradeId << " " << t.ticker
                  << " price=" << std::fixed << std::setprecision(2) << t.price
                  << " qty=" << t.quantity << "\n";

    // ---- Final books ----
    std::cout << "\n=== Final Order Books ===\n";
    engine.printAllBooks();

    // ---- Trade history ----
    std::cout << "\n=== Full Trade History ===\n";
    log.printAll();

    // ---- VWAP ----
    std::cout << "\n=== VWAP ===\n";
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "  AAPL VWAP: " << log.vwap("AAPL") << "\n";
    std::cout << "  GOOG VWAP: " << log.vwap("GOOG") << "\n";
    std::cout << "  Total trades logged: " << log.size() << "\n";

    std::cout << "\nDone.\n";
    return 0;
}
