cmake_minimum_required(VERSION 3.16)
project(limit_order_book VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Shared engine sources (used by main, bench, and tests) ──
set(ENGINE_SOURCES
    src/OrderBook.cpp
    src/MatchingEngine.cpp
    src/TradeLog.cpp
    src/OrderGenerator.cpp
)

# ── Main simulator ───────────────────────────────────────────
add_executable(limit_order_book
    src/main.cpp
    ${ENGINE_SOURCES}
)
target_include_directories(limit_order_book PRIVATE src)

# ── Benchmark ────────────────────────────────────────────────
add_executable(bench
    benchmarks/bench.cpp
    ${ENGINE_SOURCES}
)
target_include_directories(bench PRIVATE src)
