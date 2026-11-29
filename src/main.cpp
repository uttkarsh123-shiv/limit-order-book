#include <iostream>
#include <iomanip>
#include <vector>
#include "MatchingEngine.h"

static void printTrades(const std::vector<Trade>& trades) {
    for (auto& t : trades) {
        std::cout << "  TRADE #" << t.tradeId
                  << " [" << t.ticker << "]"
                  << "  price=" << std::fixed << std::setprecision(2) << t.price
                  << "  qty="    << t.quantity
                  << "  buyer="  << t.buyOrderId
                  << "  seller=" << t.sellOrderId
                  << "\n";
    }
}

int main() {
    MatchingEngine engine;

    std::cout << "=== Limit Order Book Simulator ===\n\n";

    // ---- AAPL resting orders ----
    std::cout << "-- Placing resting SELL orders for AAPL --\n";
    printTrades(engine.placeOrder(Side::SELL, "AAPL", 152.00, 100));
    printTrades(engine.placeOrder(Side::SELL, "AAPL", 151.50, 200));
    printTrades(engine.placeOrder(Side::SELL, "AAPL", 151.00, 150));

    std::cout << "\n-- Placing resting BUY orders for AAPL --\n";
    printTrades(engine.placeOrder(Side::BUY, "AAPL", 149.00, 100));
    printTrades(engine.placeOrder(Side::BUY, "AAPL", 149.50, 300));
    printTrades(engine.placeOrder(Side::BUY, "AAPL", 150.00, 200));

    std::cout << "\n-- AAPL book before crossing --\n";
    engine.printAllBooks();

    // ---- Cancellation demo ----
    std::cout << "\n-- Cancelling best ask (order id=3, 151.00 x 150) --\n";
    bool ok = engine.cancelOrder(3);
    std::cout << "  cancelOrder(3): " << (ok ? "SUCCESS" : "NOT FOUND") << "\n";

    std::cout << "\n-- AAPL book after cancelling id=3 --\n";
    engine.printAllBooks();

    // ---- Crossing order (should now skip cancelled id=3) ----
    std::cout << "\n-- Crossing BUY: price=151.50, qty=250 --\n";
    auto trades = engine.placeOrder(Side::BUY, "AAPL", 151.50, 250);
    printTrades(trades);
    std::cout << "  (should fill 200 @ 151.50 — id=3 was cancelled, id=2 is next best)\n";

    // ---- GOOG ----
    std::cout << "\n-- Placing orders for GOOG --\n";
    printTrades(engine.placeOrder(Side::SELL, "GOOG", 2800.00, 50));
    printTrades(engine.placeOrder(Side::BUY,  "GOOG", 2795.00, 30));
    printTrades(engine.placeOrder(Side::BUY,  "GOOG", 2800.00, 60)); // partial cross

    std::cout << "\n=== Final Order Books ===\n";
    engine.printAllBooks();

    std::cout << "\nDone.\n";
    return 0;
}
