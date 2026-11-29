#include "TradeLog.h"
#include <iostream>
#include <iomanip>
#include <numeric>

void TradeLog::record(const Trade& trade) {
    trades_.push_back(trade);
}

void TradeLog::recordAll(const std::vector<Trade>& trades) {
    for (auto& t : trades)
        trades_.push_back(t);
}

void TradeLog::printAll() const {
    if (trades_.empty()) {
        std::cout << "  (no trades recorded)\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  "
              << std::setw(6)  << "ID"
              << std::setw(8)  << "TICKER"
              << std::setw(12) << "PRICE"
              << std::setw(8)  << "QTY"
              << std::setw(10) << "BUYER"
              << std::setw(10) << "SELLER"
              << "\n";
    std::cout << "  " << std::string(54, '-') << "\n";
    for (auto& t : trades_) {
        std::cout << "  "
                  << std::setw(6)  << t.tradeId
                  << std::setw(8)  << t.ticker
                  << std::setw(12) << t.price
                  << std::setw(8)  << t.quantity
                  << std::setw(10) << t.buyOrderId
                  << std::setw(10) << t.sellOrderId
                  << "\n";
    }
}

void TradeLog::printTicker(const std::string& ticker) const {
    std::cout << std::fixed << std::setprecision(2);
    bool found = false;
    for (auto& t : trades_) {
        if (t.ticker == ticker) {
            if (!found) {
                std::cout << "  Trades for " << ticker << ":\n";
                found = true;
            }
            std::cout << "    #" << t.tradeId
                      << "  price=" << t.price
                      << "  qty="   << t.quantity
                      << "  buyer=" << t.buyOrderId
                      << "  seller=" << t.sellOrderId << "\n";
        }
    }
    if (!found)
        std::cout << "  No trades found for " << ticker << "\n";
}

// VWAP = sum(price_i * qty_i) / sum(qty_i)
double TradeLog::vwap(const std::string& ticker) const {
    double totalValue = 0.0;
    int    totalQty   = 0;
    for (auto& t : trades_) {
        if (t.ticker == ticker) {
            totalValue += t.price * t.quantity;
            totalQty   += t.quantity;
        }
    }
    return (totalQty > 0) ? (totalValue / totalQty) : 0.0;
}
