#include "OrderBook.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

// Insert order into the correct side at the correct price level.
// Back of queue = latest arrival → FIFO gives time priority.
void OrderBook::addOrder(const Order& order) {
    if (order.side == Side::BUY) {
        bids_[order.price].push(order);
    } else {
        asks_[order.price].push(order);
    }
}

bool OrderBook::hasBid() const {
    return !bids_.empty();
}

bool OrderBook::hasAsk() const {
    return !asks_.empty();
}
