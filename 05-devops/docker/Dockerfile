# Dockerfile — Embedded platform development environment
#
# Contains:
#   - ARM cross-compiler (arm-linux-gnueabihf-gcc)
#   - QEMU for ARM emulation
#   - CMake, Ninja build tools
#   - Python for scripting
#   - Git, curl, wget
#
# Build:  docker build -t embedded-dev .
# Use:    docker run --rm -v $(pwd):/workspace embedded-dev make -C /workspace

FROM ubuntu:24.04

# Avoid interactive prompts during apt
ENV DEBIAN_FRONTEND=noninteractive

# Install all build tools in one layer (minimizes image layers)
RUN apt-get update && apt-get install -y \
    # ARM cross-compilation toolchain
    gcc-arm-linux-gnueabihf \
    g++-arm-linux-gnueabihf \
    binutils-arm-linux-gnueabihf \
    # Build systems
    cmake \
    ninja-build \
    make \
    pkg-config \
    # QEMU for ARM emulation
    qemu-system-arm \
    qemu-user-static \
    # Development utilities
    git \
    curl \
    wget \
    python3 \
    python3-pip \
    # Kernel build dependencies
    bc \
    bison \
    flex \
    libssl-dev \
    libelf-dev \
    # Debugging
    gdb-multiarch \
    && rm -rf /var/lib/apt/lists/*

# Set up cross-compilation environment variables
ENV ARCH=arm
ENV CROSS_COMPILE=arm-linux-gnueabihf-
ENV CC=arm-linux-gnueabihf-gcc
ENV CXX=arm-linux-gnueabihf-g++

# Working directory inside the container
WORKDIR /workspace

# Default command: show versions so you can verify the environment
CMD ["bash", "-c", "\
    echo '=== Embedded Dev Container ===' && \
    echo 'ARM GCC:' $(arm-linux-gnueabihf-gcc --version | head -1) && \
    echo 'QEMU:   ' $(qemu-system-arm --version | head -1) && \
    echo 'CMake:  ' $(cmake --version | head -1) && \
    echo '' && \
    echo 'Mount your repo with: docker run -v $(pwd):/workspace embedded-dev make' \
"]
