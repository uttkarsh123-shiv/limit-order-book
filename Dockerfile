# ─────────────────────────────────────────────
# Stage 1: builder
# Full GCC 13 image — compiles the project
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
# Use debian:trixie-slim — ships libstdc++ compatible with GCC 13
# Final image ~120MB vs ~1.4GB builder
# ─────────────────────────────────────────────
FROM debian:trixie-slim

RUN apt-get update \
 && apt-get install -y libstdc++6 \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy only the compiled binary from builder
COPY --from=builder /app/build/limit_order_book .

CMD ["./limit_order_book"]
