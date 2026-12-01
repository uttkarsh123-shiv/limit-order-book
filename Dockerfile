# ─────────────────────────────────────────────
# Stage 1: builder
# Full GCC image — compiles the project
# ─────────────────────────────────────────────
FROM gcc:13 AS builder

WORKDIR /app

# Install CMake
RUN apt-get update && apt-get install -y cmake && rm -rf /var/lib/apt/lists/*

# Copy source
COPY . .

# Configure and build in Release mode
RUN cmake -B build -S . -DCMAKE_BUILD_TYPE=Release \
 && cmake --build build --parallel

# ─────────────────────────────────────────────
# Stage 2: runtime
# Minimal debian image — only the binary
# Final image is ~120MB instead of ~1.4GB
# ─────────────────────────────────────────────
FROM debian:bookworm-slim

WORKDIR /app

# Copy only the compiled binary from builder
COPY --from=builder /app/build/limit_order_book .

CMD ["./limit_order_book"]
