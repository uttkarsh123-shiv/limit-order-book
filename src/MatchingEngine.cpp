#include "MatchingEngine.h"
#include <iostream>
#include <algorithm>

// Place an order: assign ID/timestamp, attempt to match, rest remainder.
std::vector<Trade> MatchingEngine::placeOrder(Side side, const std::string& ticker,
                                               double price, int quantity) {
    Order incoming(nextOrderId_++, side, ticker, price, quantity, ++timestamp_);
    OrderBook& book = books_[ticker];
    return match(incoming, book);
}

// Core price-time priority match loop.
// A BUY order matches against the cheapest resting SELL (ask) if ask <= bid price.
// A SELL order matches against the most expensive resting BUY (bid) if bid >= ask price.
std::vector<Trade> MatchingEngine::match(Order& incoming, OrderBook& book) {
    std::vector<Trade> trades;

    while (incoming.quantity > 0) {
        bool canMatch = false;

        if (incoming.side == Side::BUY && book.hasAsk()) {
            canMatch = (book.bestAsk().price <= incoming.price);
        } else if (incoming.side == Side::SELL && book.hasBid()) {
            canMatch = (book.bestBid().price >= incoming.price);
        }

        if (!canMatch) break;

        // Grab the resting order on the opposite side
        Order& resting = (incoming.side == Side::BUY)
                             ? book.bestAsk()
                             : book.bestBid();

        int fillQty = std::min(incoming.quantity, resting.quantity);
        double fillPrice = resting.price; // resting order sets the price

        // Determine buyer/seller IDs
        uint64_t buyId  = (incoming.side == Side::BUY)  ? incoming.id : resting.id;
        uint64_t sellId = (incoming.side == Side::SELL) ? incoming.id : resting.id;

        trades.emplace_back(nextTradeId_++, incoming.ticker,
                            buyId, sellId, fillPrice, fillQty, timestamp_);

        // Reduce quantities
        incoming.quantity -= fillQty;
        resting.quantity  -= fillQty;

        // Remove fully-filled resting order
        if (resting.quantity == 0) {
            if (incoming.side == Side::BUY)  book.popBestAsk();
            else                              book.popBestBid();
        }
    }

    // If the incoming order has remaining quantity, add it to the book
    if (incoming.quantity > 0) {
        book.addOrder(incoming);
    }

    return trades;
}

void MatchingEngine::printAllBooks() const {
    for (auto& [ticker, book] : books_) {
        std::cout << "\n=== Order Book: " << ticker << " ===\n";
        book.printDepth();
    }
}
