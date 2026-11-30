#include "MatchingEngine.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

std::vector<Trade> MatchingEngine::placeOrder(Side side, const std::string& ticker,
                                               double price, int quantity) {
    Order incoming(nextOrderId_++, side, ticker, price, quantity, ++timestamp_);
    OrderBook& book = books_[ticker];
    return match(incoming, book);
}

// Mark order as cancelled via the O(1) index.
// The order stays in its queue but gets skipped during matching.
bool MatchingEngine::cancelOrder(uint64_t orderId) {
    auto it = orderIndex_.find(orderId);
    if (it == orderIndex_.end()) return false;
    it->second->cancelled = true;
    orderIndex_.erase(it);
    return true;
}

std::vector<Trade> MatchingEngine::match(Order& incoming, OrderBook& book) {
    std::vector<Trade> trades;

    while (incoming.quantity > 0) {
        // Drain any cancelled orders from the top of the opposite side
        if (incoming.side == Side::BUY) {
            while (book.hasAsk() && book.bestAsk().cancelled)
                book.popBestAsk();
        } else {
            while (book.hasBid() && book.bestBid().cancelled)
                book.popBestBid();
        }

        bool canMatch = false;
        if (incoming.side == Side::BUY && book.hasAsk())
            canMatch = (book.bestAsk().price <= incoming.price);
        else if (incoming.side == Side::SELL && book.hasBid())
            canMatch = (book.bestBid().price >= incoming.price);

        if (!canMatch) break;

        Order& resting = (incoming.side == Side::BUY)
                             ? book.bestAsk()
                             : book.bestBid();

        int    fillQty   = std::min(incoming.quantity, resting.quantity);
        double fillPrice = resting.price;

        uint64_t buyId  = (incoming.side == Side::BUY)  ? incoming.id : resting.id;
        uint64_t sellId = (incoming.side == Side::SELL) ? incoming.id : resting.id;

        trades.emplace_back(nextTradeId_++, incoming.ticker,
                            buyId, sellId, fillPrice, fillQty, timestamp_);

        incoming.quantity -= fillQty;
        resting.quantity  -= fillQty;

        if (resting.quantity == 0) {
            orderIndex_.erase(resting.id);
            if (incoming.side == Side::BUY)  book.popBestAsk();
            else                              book.popBestBid();
        }
    }

    // Rest the remainder and index it for fast cancel lookup
    if (incoming.quantity > 0) {
        book.addOrder(incoming);
        // Index the pointer to the order now sitting in the book's queue
        Order& resting = (incoming.side == Side::BUY)
                             ? book.bestBid()   // just added, it's at top if only one
                             : book.bestAsk();
        // Walk to find our order by id (safe: we just inserted at this price level)
        orderIndex_[incoming.id] = &book.getOrderRef(incoming.id, incoming.side);
    }

    return trades;
}

void MatchingEngine::printAllBooks() const {
    for (auto& [ticker, book] : books_) {
        std::cout << "\n=== Order Book: " << ticker << " ===\n";
        std::cout << std::fixed << std::setprecision(2);
        if (book.hasBid() && book.hasAsk()) {
            std::cout << "  Best Bid: " << book.bestBidPrice()
                      << "   Best Ask: " << book.bestAskPrice()
                      << "   Mid: " << book.midPrice()
                      << "   Spread: " << book.spread()
                      << " (" << std::setprecision(4) << book.spreadPct() << "%)\n";
        } else if (book.hasBid()) {
            std::cout << "  Best Bid: " << book.bestBidPrice() << "   (no asks)\n";
        } else if (book.hasAsk()) {
            std::cout << "  Best Ask: " << book.bestAskPrice() << "   (no bids)\n";
        }
        book.printDepth();
    }
}
