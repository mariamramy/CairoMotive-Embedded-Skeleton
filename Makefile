# Root Makefile — builds all skeleton modules in order.
#
# Usage:
#   make              - build everything
#   make test         - run all tests
#   make clean        - clean all build outputs
#   make module-01    - build only the Linux kernel module

.PHONY: all test clean module-01 module-03 module-04

all: module-01 module-03

module-01:
	@echo "=== Module 01: Embedded Linux kernel module ==="
	$(MAKE) -C 01-embedded-linux/kernel ARCH=arm \
	        CROSS_COMPILE=arm-linux-gnueabihf- || \
	$(MAKE) -C 01-embedded-linux/kernel   # fall back to native if no cross-compiler

module-03:
	@echo "=== Module 03: Shared memory IPC demo ==="
	$(MAKE) -C 03-hypervisor/ipc

test:
	@echo "=== Running all tests ==="
	$(MAKE) -C 03-hypervisor/ipc test

clean:
	$(MAKE) -C 01-embedded-linux/kernel clean || true
	$(MAKE) -C 03-hypervisor/ipc clean
