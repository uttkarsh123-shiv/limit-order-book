#pragma once
#include <vector>
#include <string>
#include <random>
#include <unordered_map>
#include "Order.h"

struct WorkloadEvent {
    enum class Type { PLACE, CANCEL } type;

    Side        side;
    std::string ticker;
    Price       price;    // fixed-point cents
    int         quantity;
    uint64_t    cancelId;

    static WorkloadEvent place(Side s, const std::string& t, Price p, int q) {
        WorkloadEvent e;
        e.type = Type::PLACE; e.side = s; e.ticker = t;
        e.price = p; e.quantity = q; e.cancelId = 0;
        return e;
    }

    static WorkloadEvent cancel(uint64_t id) {
        WorkloadEvent e;
        e.type = Type::CANCEL; e.cancelId = id;
        e.side = Side::BUY; e.price = 0; e.quantity = 0;
        return e;
    }
};

class OrderGenerator {
public:
    explicit OrderGenerator(uint32_t seed = 42);
    std::vector<WorkloadEvent> generate(int numOrders = 100'000);

private:
    std::mt19937 rng_;

    const std::vector<std::string> tickers_    = {"AAPL", "GOOG", "MSFT", "AMZN"};
    // Base prices in cents: $150.00, $2800.00, $300.00, $3400.00
    const std::vector<Price>       basePrices_ = {15000, 280000, 30000, 340000};

    std::unordered_map<std::string, Price> lastPrice_; // cents
    std::vector<uint64_t>                  restingIds_;
    uint64_t                               nextId_ = 1;

    Price nextPrice(const std::string& ticker);
};
