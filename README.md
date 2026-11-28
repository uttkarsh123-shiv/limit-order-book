# limit-order-book

A high-performance limit order book simulator written in C++17, implementing core exchange mechanics found in real financial markets.

## Features

- **Buy/Sell order management** — place limit orders with price, quantity, and ticker
- **Price-time priority matching** — best price wins; ties broken by arrival time
- **Partial fills** — orders fill across multiple counterparties when needed
- **Order cancellation** — cancel any resting order by ID in O(1)
- **Trade log** — full history of every fill with VWAP calculation
- **Multi-ticker support** — independent order books per symbol (AAPL, GOOG, etc.)

## Build

```bash
cmake -B build -S . -G "MinGW Makefiles"   # Windows
cmake -B build -S .                        # Linux/macOS
cmake --build build
./build/limit_order_book
```

## Project Structure

```
src/
  Order.h              — Order and Trade data types
  OrderBook.h/.cpp     — Per-ticker bid/ask book (map + queue)
  MatchingEngine.h/.cpp — Routes orders, runs match loop
  TradeLog.h/.cpp      — Append-only fill history
  main.cpp             — Simulation demo
```

## Concepts Demonstrated

- `std::map` with custom comparator for price-sorted order levels
- `std::queue` for time-priority within each price level
- `std::unordered_map` for O(1) ticker routing and order lookup
- `std::vector` for trade history
- Partial fill logic with remainder re-insertion

## License

MIT
