#include "OrderBook.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

void OrderBook::addOrder(const Order& order) {
    if (order.side == Side::BUY) {
        bids_[order.price].push(order);
    } else {
        asks_[order.price].push(order);
    }
}

bool OrderBook::hasBid() const { return !bids_.empty(); }
bool OrderBook::hasAsk() const { return !asks_.empty(); }

Order& OrderBook::bestBid() {
    if (bids_.empty()) throw std::runtime_error("No bids in book");
    return bids_.begin()->second.front();
}

Order& OrderBook::bestAsk() {
    if (asks_.empty()) throw std::runtime_error("No asks in book");
    return asks_.begin()->second.front();
}

// Remove the front order from the best bid level.
// If that price level empties, remove the level from the map too.
void OrderBook::popBestBid() {
    if (bids_.empty()) return;
    auto& q = bids_.begin()->second;
    q.pop();
    if (q.empty()) bids_.erase(bids_.begin());
}

void OrderBook::popBestAsk() {
    if (asks_.empty()) return;
    auto& q = asks_.begin()->second;
    q.pop();
    if (q.empty()) asks_.erase(asks_.begin());
}

// Print top N bid and ask levels as a simple depth table.
void OrderBook::printDepth(int levels) const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  ASK\n";

    // Print asks from worst to best (reverse) so best ask is closest to spread
    std::vector<std::pair<double,int>> askLevels;
    for (auto& [price, q] : asks_) {
        int total = 0;
        std::queue<Order> tmp = q;
        while (!tmp.empty()) { total += tmp.front().quantity; tmp.pop(); }
        askLevels.push_back({price, total});
        if ((int)askLevels.size() == levels) break;
    }
    for (auto it = askLevels.rbegin(); it != askLevels.rend(); ++it)
        std::cout << "  " << std::setw(8) << it->first
                  << "  |  " << it->second << "\n";

    std::cout << "  ----------\n";

    // Print bids from best to worst
    int count = 0;
    for (auto& [price, q] : bids_) {
        int total = 0;
        std::queue<Order> tmp = q;
        while (!tmp.empty()) { total += tmp.front().quantity; tmp.pop(); }
        std::cout << "  " << std::setw(8) << price
                  << "  |  " << total << "\n";
        if (++count == levels) break;
    }
    std::cout << "  BID\n";
}
