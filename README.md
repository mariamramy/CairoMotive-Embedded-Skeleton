# Embedded Platform Skeleton

A learning scaffold for the CairoMotive graduation project:  
**Embedded Linux + Android + Hypervisor Platform Development (#70004)**

This repo teaches the team **what tools to use and how all layers fit together** before writing production code. Each module is a minimal, runnable example with comments explaining the *why*, not just the *how*.

---

## Repo layout

```
embedded-platform-skeleton/
├── 01-embedded-linux/      # Linux kernel config, custom driver, boot scripts
├── 02-android/             # HAL stub, AIDL interface, minimal service
├── 03-hypervisor/          # Hypervisor config, inter-VM IPC demo
├── 04-middleware/          # SOME/IP, DDS, and shared-memory IPC demos
├── 05-devops/              # Dockerfile, CI pipeline, QEMU launch script
├── docs/                   # Architecture notes, glossary, references
└── tools/                  # QEMU helpers, build wrappers
```

## How to use this repo

1. **Start with `docs/architecture.md`** — read the big picture first.
2. Work through modules **01 → 05** in order. Each has its own `README.md`.
3. Every module has a `run.sh` (or `Makefile`) so you can test it immediately.
4. Use the `docs/glossary.md` when you hit an unfamiliar term.

## Quick start (needs Docker + QEMU)

```bash
# Build the Linux image in a container (no host deps needed)
cd 05-devops && docker build -t embedded-dev .

# Boot a minimal Linux in QEMU (takes ~30s first time)
cd tools/qemu && ./launch-linux.sh

# Run the SOME/IP demo (two terminals)
cd 04-middleware/someip
./server &
./client
```

## Team skill map

| Module | Owner (suggested) | Core tools |
|--------|-------------------|------------|
| 01 Embedded Linux | Member A | Yocto, GCC cross, GDB |
| 02 Android | Member B | AOSP, ADB, AIDL compiler |
| 03 Hypervisor | Member C | Xen / KVM, libvirt |
| 04 Middleware | Member D | vsomeip, FastDDS |
| 05 DevOps | Member E | Docker, GitHub Actions, QEMU |

## Prerequisites

- Docker (for cross-compilation without trashing your host)
- QEMU (for running Linux/Android without real hardware)
- Python 3.10+
- `arm-linux-gnueabihf-gcc` or Buildroot toolchain

See `docs/setup.md` for install instructions per OS.
