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

// Returns reference to the front order at the best bid price.
// Best bid = highest price (map<double, ..., greater<double>> gives that as begin()).
Order& OrderBook::bestBid() {
    if (bids_.empty()) throw std::runtime_error("No bids in book");
    return bids_.begin()->second.front();
}

// Returns reference to the front order at the best ask price.
// Best ask = lowest price (default ascending map gives that as begin()).
Order& OrderBook::bestAsk() {
    if (asks_.empty()) throw std::runtime_error("No asks in book");
    return asks_.begin()->second.front();
}
