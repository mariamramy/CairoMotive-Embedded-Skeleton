# Makefile for shared memory IPC demo
#
# Usage:
#   make              - build for the host (native)
#   make arm          - cross-compile for ARM
#   make test         - build and run a quick self-test
#   make clean        - remove binaries

CC      ?= gcc
CFLAGS  = -Wall -Wextra -O2 -g
LIBS    = -lrt -lpthread

SRCS = shm_writer.c shm_reader.c
BINS = shm_writer shm_reader

all: $(BINS)

shm_writer: shm_writer.c
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

shm_reader: shm_reader.c
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

# Run a quick self-test (writer in background, reader in foreground)
test: all
	@echo "==> Running IPC self-test"
	./shm_writer &
	./shm_reader
	@echo "==> Test passed"

# Cross-compile for ARM
arm:
	$(MAKE) CC=arm-linux-gnueabihf-gcc \
	        shm_writer shm_reader
	mv shm_writer shm_writer_arm
	mv shm_reader shm_reader_arm
	@echo "Built: shm_writer_arm, shm_reader_arm"

clean:
	rm -f $(BINS) shm_writer_arm shm_reader_arm

.PHONY: all test arm clean
