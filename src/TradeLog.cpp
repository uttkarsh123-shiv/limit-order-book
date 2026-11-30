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

int TradeLog::totalVolume(const std::string& ticker) const {
    int vol = 0;
    for (auto& t : trades_)
        if (t.ticker == ticker) vol += t.quantity;
    return vol;
}

double TradeLog::highPrice(const std::string& ticker) const {
    double high = 0.0;
    for (auto& t : trades_)
        if (t.ticker == ticker && t.price > high) high = t.price;
    return high;
}

double TradeLog::lowPrice(const std::string& ticker) const {
    double low = -1.0;
    for (auto& t : trades_)
        if (t.ticker == ticker && (low < 0.0 || t.price < low)) low = t.price;
    return (low < 0.0) ? 0.0 : low;
}

int TradeLog::tradeCount(const std::string& ticker) const {
    int count = 0;
    for (auto& t : trades_)
        if (t.ticker == ticker) ++count;
    return count;
}

void TradeLog::printStats(const std::string& ticker) const {
    int    count  = tradeCount(ticker);
    if (count == 0) {
        std::cout << "  No trades for " << ticker << "\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  " << ticker << ":\n"
              << "    Trades  : " << count << "\n"
              << "    Volume  : " << totalVolume(ticker) << " shares\n"
              << "    High    : " << highPrice(ticker) << "\n"
              << "    Low     : " << lowPrice(ticker) << "\n"
              << "    VWAP    : " << std::setprecision(4) << vwap(ticker) << "\n";
}

void TradeLog::printAllStats() const {
    // Collect unique tickers in order of first appearance
    std::vector<std::string> seen;
    for (auto& t : trades_) {
        bool found = false;
        for (auto& s : seen) if (s == t.ticker) { found = true; break; }
        if (!found) seen.push_back(t.ticker);
    }
    std::cout << "  " << std::string(36, '-') << "\n";
    for (auto& ticker : seen)
        printStats(ticker);
    std::cout << "  " << std::string(36, '-') << "\n";
    std::cout << "  Total trades across all tickers: " << size() << "\n";
}
