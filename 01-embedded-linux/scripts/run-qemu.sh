#!/bin/bash
# run-qemu.sh — Boot the custom Linux image in QEMU (ARM virt board).
#
# What this teaches:
#   - How QEMU emulates hardware your team doesn't physically own
#   - The boot arguments (kernel command line) a real board uses
#   - How to expose a serial console for debugging
#
# Prerequisites:
#   apt install qemu-system-arm   (Debian/Ubuntu)
#   brew install qemu             (macOS)

set -euo pipefail

KERNEL="${1:-zImage}"          # compiled ARM kernel image
ROOTFS="${2:-rootfs.ext4}"     # ext4 filesystem image
DTB="${3:-virt.dtb}"           # device tree blob (QEMU can generate this)

echo "==> Launching QEMU ARM virtual board"
echo "    Kernel : $KERNEL"
echo "    Rootfs : $ROOTFS"
echo ""
echo "    Login  : root (no password)"
echo "    Exit   : Ctrl-A X"
echo ""

qemu-system-arm \
    -M virt \                          # 'virt' is a generic ARM board great for dev
    -cpu cortex-a15 \                  # emulate a Cortex-A15 core
    -m 512M \                          # 512 MB RAM
    -kernel "$KERNEL" \
    -drive  file="$ROOTFS",format=raw,if=virtio \
    -append "root=/dev/vda rw console=ttyAMA0 loglevel=4" \
    -nographic \                       # serial console only (no GUI window)
    -netdev user,id=net0 \             # NAT networking (lets the guest reach the internet)
    -device virtio-net-device,netdev=net0

# TODO for your team:
#   - Add -dtb "$DTB" once you have a device tree
#   - Add -smp 2 to emulate two CPU cores
#   - Replace -M virt with the target board's machine type once you have real hardware
