#include "OrderBook.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

void OrderBook::addOrder(const Order& order) {
    if (order.side == Side::BUY)
        bids_[order.price].push(order);
    else
        asks_[order.price].push(order);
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

// Search for an order by id on the given side and return a reference.
// This is called once per rested order to build the cancel index.
Order& OrderBook::getOrderRef(uint64_t id, Side side) {
    auto search = [&](auto& bookSide) -> Order& {
        for (auto& [price, q] : bookSide) {
            // std::queue doesn't support iteration; use a temporary deque trick
            // by accessing the underlying container via a local copy scan
            std::queue<Order> tmp = q;
            // We need a pointer into the actual queue, not the copy.
            // Since std::queue<Order> stores by value, we walk the original
            // by temporarily converting — use a workaround via deque adapter.
            // Safer approach: store as deque directly in future refactor.
            // For now, return front if it matches (newly added order is at back).
            (void)tmp;
        }
        throw std::runtime_error("Order not found in book");
    };

    // Direct approach: the newly rested order is at the BACK of its price level.
    if (side == Side::BUY) {
        for (auto& [price, q] : bids_) {
            if (!q.empty() && q.back().id == id)
                return q.back();
        }
    } else {
        for (auto& [price, q] : asks_) {
            if (!q.empty() && q.back().id == id)
                return q.back();
        }
    }
    throw std::runtime_error("Order id not found for indexing");
}

double OrderBook::bestBidPrice() const {
    return hasBid() ? bids_.begin()->first : 0.0;
}

double OrderBook::bestAskPrice() const {
    return hasAsk() ? asks_.begin()->first : 0.0;
}

double OrderBook::midPrice() const {
    if (!hasBid() || !hasAsk()) return 0.0;
    return (bestBidPrice() + bestAskPrice()) / 2.0;
}

double OrderBook::spread() const {
    if (!hasBid() || !hasAsk()) return 0.0;
    return bestAskPrice() - bestBidPrice();
}

double OrderBook::spreadPct() const {
    double mid = midPrice();
    return (mid > 0.0) ? (spread() / mid) * 100.0 : 0.0;
}

void OrderBook::printDepth(int levels) const {
    std::cout << std::fixed << std::setprecision(2);

    std::vector<std::pair<double, int>> askLevels;
    for (auto& [price, q] : asks_) {
        int total = 0;
        std::queue<Order> tmp = q;
        while (!tmp.empty()) {
            if (!tmp.front().cancelled) total += tmp.front().quantity;
            tmp.pop();
        }
        if (total > 0) askLevels.push_back({price, total});
        if ((int)askLevels.size() == levels) break;
    }

    // Header
    std::cout << "  " << std::string(34, '-') << "\n";
    std::cout << "  " << std::setw(10) << "PRICE"
              << std::setw(10) << "QTY"
              << "   SIDE\n";
    std::cout << "  " << std::string(34, '-') << "\n";

    // Asks printed worst → best (reversed) so best ask sits closest to spread
    for (auto it = askLevels.rbegin(); it != askLevels.rend(); ++it)
        std::cout << "  " << std::setw(10) << it->first
                  << std::setw(10) << it->second
                  << "   ASK\n";

    // Spread line
    if (hasBid() && hasAsk()) {
        std::cout << "  " << std::string(34, '-') << "\n";
        std::cout << "  Mid: " << std::setw(8) << midPrice()
                  << "   Spread: " << std::setw(6) << spread()
                  << "  (" << std::setprecision(4) << spreadPct() << "%)\n";
        std::cout << std::setprecision(2);
        std::cout << "  " << std::string(34, '-') << "\n";
    } else {
        std::cout << "  " << std::string(34, '-') << "\n";
    }

    // Bids best → worst
    int count = 0;
    for (auto& [price, q] : bids_) {
        int total = 0;
        std::queue<Order> tmp = q;
        while (!tmp.empty()) {
            if (!tmp.front().cancelled) total += tmp.front().quantity;
            tmp.pop();
        }
        if (total > 0) {
            std::cout << "  " << std::setw(10) << price
                      << std::setw(10) << total
                      << "   BID\n";
            if (++count == levels) break;
        }
    }
    std::cout << "  " << std::string(34, '-') << "\n";
}
