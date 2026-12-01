# limit-order-book

![CI](https://github.com/uttkarsh123-shiv/limit-order-book/actions/workflows/ci.yml/badge.svg)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)
![Docker](https://img.shields.io/docker/pulls/utkarsh904/limit-order-book)

A limit order book simulator written in C++17, implementing the core matching engine mechanics found in real financial exchanges — price-time priority, partial fills, order cancellation, and per-ticker statistics.

---

## Features

### Core Engine
- **Price-time priority matching** — best price wins; among equal prices, earlier orders fill first
- **Partial fills** — an order fills across multiple resting counterparties when no single one covers the full quantity; the remainder rests in the book
- **Order cancellation** — cancel any resting order by ID in O(1) using an `unordered_map` index; cancelled orders are lazily drained from queues during matching

### Order Book
- Independent order book per ticker symbol (`AAPL`, `GOOG`, etc.)
- Bid side: `std::map<double, std::queue<Order>, std::greater<double>>` — highest price first
- Ask side: `std::map<double, std::queue<Order>>` — lowest price first
- `std::queue` at each price level enforces arrival-time priority within that level
- Depth display with best bid/ask, mid-price, spread, and spread %

### Trade Log
- Append-only `std::vector<Trade>` recording every fill
- Per-ticker filtering and formatted table output
- **VWAP** — volume-weighted average price per ticker
- **Statistics per ticker** — trade count, total volume, session high, session low

---

## Project Structure

```
src/
  Order.h                — Order and Trade structs, Side enum
  OrderBook.h/.cpp       — Per-ticker bid/ask book (map + queue), depth display
  MatchingEngine.h/.cpp  — Order routing, match loop, cancellation index
  TradeLog.h/.cpp        — Fill history, VWAP, per-ticker stats
  main.cpp               — Simulation demo (AAPL + GOOG scenarios)
```

---

## Docker

Pull and run without building from source:

```bash
docker pull utkarsh904/limit-order-book
docker run --rm utkarsh904/limit-order-book
```

Image on Docker Hub: [utkarsh904/limit-order-book](https://hub.docker.com/r/utkarsh904/limit-order-book)

The image uses a two-stage build — GCC 13 compiles the binary, then only the binary is copied into a minimal `debian:trixie-slim` runtime (~120MB total).

## Benchmark Results

Measured on Windows, MinGW GCC 16.2, Release build (`-O2`), seed=42.

```
Config:
  Orders     : 100,000
  Tickers    : AAPL, GOOG, MSFT, AMZN
  Cancel rate: ~20%
  Seed       : 42 (deterministic)
  Warmup     : 1,000 orders (excluded from timing)

Throughput:
  Total events      : 120,182  (100k orders + 20k cancel events)
  Orders placed     : 100,000
  Cancel attempts   :  20,182
  Successful cancels:   6,024
  Total time        :  163.61 ms
  Throughput        :  734,572 events/sec

Latency (per event):
  Min  :  0.00 µs
  Avg  :  1.28 µs
  p50  :  0.90 µs
  p95  :  3.60 µs
  p99  :  6.80 µs
  Max  : 1916.00 µs  (occasional OS jitter)

Execution results:
  Trades matched : 89,870
  AAPL VWAP      : 104.4490
  GOOG VWAP      : 2921.7723
  MSFT VWAP      : 207.3856
  AMZN VWAP      : 3439.8157

Depth degradation (O(log n) validation):
  Depth    100 →  3,598,416 orders/sec
  Depth  1,000 →  2,401,536 orders/sec
  Depth 10,000 →  3,173,595 orders/sec
  Depth 50,000 →  4,405,286 orders/sec
```

Run it yourself:
```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/bench
```

---



```bash
# Windows (MinGW)
cmake -B build -S . -G "MinGW Makefiles"
cmake --build build
.\build\limit_order_book.exe

# Linux / macOS
cmake -B build -S .
cmake --build build
./build/limit_order_book
```

Requires: CMake 3.16+, C++17 compiler (GCC / Clang / MSVC).

---

## Sample Output

```
=== Order Book: AAPL ===
  Best Bid: 150.00   Best Ask: 151.00   Mid: 150.50   Spread: 1.00 (0.6645%)
  ----------------------------------
       PRICE       QTY   SIDE
  ----------------------------------
      152.00       100   ASK
      151.50       200   ASK
      151.00       150   ASK
  ----------------------------------
  Mid:   150.50   Spread:   1.00  (0.6645%)
  ----------------------------------
      150.00       200   BID
      149.50       300   BID
      149.00       100   BID
  ----------------------------------

=== Full Trade History ===
      ID  TICKER       PRICE     QTY     BUYER    SELLER
  ------------------------------------------------------
       1    AAPL      151.50     200         7         2
       2    AAPL      151.50      50         7         8
       3    AAPL      150.00      50         6         9
       4    GOOG     2800.00      50        13        10
       5    GOOG     2805.00     100        14        11

=== Per-Ticker Statistics ===
  AAPL:
    Trades  : 3
    Volume  : 300 shares
    High    : 151.50
    Low     : 150.00
    VWAP    : 151.2500
  GOOG:
    Trades  : 2
    Volume  : 150 shares
    High    : 2805.00
    Low     : 2800.00
    VWAP    : 2803.3333
  Total trades across all tickers: 5
```

---

## C++ Concepts Demonstrated

| Concept | Used for |
|---------|----------|
| `std::map` with custom comparator | Price-sorted bid/ask levels |
| `std::queue` | FIFO time priority within each price level |
| `std::unordered_map` | O(1) ticker routing and cancel index |
| `std::vector` | Trade history storage |
| `std::chrono` | Timestamps and benchmarking (Day 5) |
| Templates / lambdas | Search helpers in OrderBook |
| Struct with constructor | Order and Trade value types |

---

## Known Limitations

- **Single-threaded** — no mutex protection; not safe for concurrent order placement
- **In-memory only** — no persistence; all state is lost on exit
- **Limit orders only** — no market orders, IOC, FOK, or MOO order types
- **No tick size enforcement** — any double is a valid price
- **No participant tracking** — no account balances or position limits
- **Floating-point prices** — `double` can accumulate rounding error at extreme prices
- **Lazy cancel memory** — cancelled orders remain in queues until encountered during matching
- **No network layer** — no FIX protocol or socket interface

See [LIMITATIONS.md](LIMITATIONS.md) for root causes and production-grade fixes for each constraint.

---

## Roadmap

- [ ] `OrderGenerator` — random walk price simulation for large-scale testing
- [ ] Benchmark — throughput (orders/sec) and match latency (µs/order)
- [ ] Unit tests — 8 deterministic test cases covering all matching scenarios
- [ ] GitHub Actions CI — automated build and test on every push

---

## License

MIT
