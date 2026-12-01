# Known Limitations

This document describes the current constraints of the limit-order-book simulator.
Each limitation is listed with its root cause and what a production system would do instead.

---

## 1. Single-threaded only

**What it means:** All order placement, matching, and cancellation runs on one thread.
Placing two orders simultaneously from different threads will corrupt internal state.

**Root cause:** `MatchingEngine::books_` and `orderIndex_` have no mutex protection.

**Production fix:** Per-ticker `std::shared_mutex` — AAPL and GOOG can then match in
parallel without blocking each other. The cancel index needs its own lock or a
lock-free structure (e.g. `tbb::concurrent_hash_map`).

---

## 2. In-memory only — no persistence

**What it means:** All order book state and trade history are lost when the process exits.
There is no way to replay a session or recover from a crash.

**Root cause:** Everything lives in `std::vector`, `std::map`, and `std::queue` on the heap.

**Production fix:** Write-ahead log (WAL) — every `placeOrder` and `cancelOrder` call
appends a record to a file before modifying in-memory state. On restart, replay the log
to reconstruct the book.

---

## 3. Limit orders only

**What it means:** Only limit orders (price + quantity) are supported.
The following common order types are missing:

| Type | Behaviour | Status |
|------|-----------|--------|
| Market order | Fill immediately at best available price | Not implemented |
| IOC (Immediate-Or-Cancel) | Fill what you can, cancel the rest | Not implemented |
| FOK (Fill-Or-Kill) | Fill entirely or cancel entirely | Not implemented |
| MOO / MOC | Fill at market open/close price | Not implemented |

**Production fix:** Add an `OrderType` enum field to the `Order` struct and handle
each type in the match loop before resting the remainder.

---

## 4. Floating-point prices

**What it means:** Prices are stored as `double`. IEEE 754 floating-point arithmetic
can accumulate rounding errors — `150.10 + 0.20` may not equal `150.30` exactly.

**Root cause:** `double` is convenient but not safe for financial calculations
where exact decimal representation is required.

**Production fix:** Use a fixed-point integer type — store prices as `int64_t`
in units of the smallest tick (e.g. price in cents: $151.50 → 15150).
All arithmetic is then exact integer math.

---

## 5. No tick size enforcement

**What it means:** Any price is accepted — `151.001`, `149.9999`, or `0.00001` are all valid.
Real exchanges enforce a minimum price increment (tick size), e.g. $0.01 for equities.

**Production fix:** Add a per-ticker tick size configuration and validate every incoming
order price against it before inserting into the book.

---

## 6. No participant tracking

**What it means:** Orders carry a buyer/seller ID in the `Trade` record but there is no
`Participant` entity with a balance, position limit, or risk check.
Nothing prevents a single participant from placing unlimited orders.

**Production fix:** Add a `ParticipantManager` that checks buying power before
accepting an order and updates positions after each fill.

---

## 7. Lazy cancel memory usage

**What it means:** A cancelled order is flagged but stays in its `std::queue` until
the matching loop reaches it. If many orders are cancelled on a deep price level,
memory is held longer than necessary.

**Root cause:** `std::queue` does not support random removal.

**Production fix:** Replace `std::queue<Order>` with `std::list<Order>`.
A `std::list` iterator is stable — the cancel index can store an iterator
and call `list::erase` in O(1), freeing memory immediately.

---

## 8. No network / protocol layer

**What it means:** Orders are placed by direct C++ function calls only.
There is no socket interface, no FIX protocol support, and no way to connect
an external client.

**Production fix:** Add a FIX 4.2/4.4 session layer or a simple TCP server
that accepts JSON order messages. The matching engine itself stays unchanged —
the network layer just translates wire messages into `placeOrder` calls.

---

## Summary table

| Limitation | Severity | Effort to fix |
|------------|----------|---------------|
| Single-threaded | High | Medium — per-ticker mutex |
| No persistence | High | High — WAL implementation |
| Limit orders only | Medium | Medium — OrderType enum |
| Floating-point prices | Medium | Low — switch to int64_t |
| No tick size | Low | Low — validation on insert |
| No participant tracking | Medium | High — new subsystem |
| Lazy cancel memory | Low | Low — list instead of queue |
| No network layer | High | High — FIX or TCP server |
