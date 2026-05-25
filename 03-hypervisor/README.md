# Module 03 — Hypervisor & inter-VM communication

## Learning goals

1. Understand Type-1 vs Type-2 hypervisors.
2. Boot two VMs using QEMU+KVM on your laptop (simulating a real hypervisor).
3. Make the two VMs talk to each other via shared memory.
4. Understand how Linux and Android could coexist on real hardware.

## Files

```
03-hypervisor/
├── config/
│   ├── dom0.cfg              ← Xen Dom0 config (management VM)
│   ├── domu-linux.cfg        ← Xen DomU config for the Linux guest
│   └── domu-android.cfg      ← Xen DomU config for the Android guest
└── ipc/
    ├── shm_writer.c          ← process A: writes into shared memory
    ├── shm_reader.c          ← process B: reads from shared memory
    └── Makefile
```

## Key concept: how Xen separates Linux and Android

```
┌──────────────────────────────────────────────────────┐
│  Dom0  (privileged Linux — manages the other VMs)     │
│    xenstore, xl toolstack, device assignment          │
├───────────────────┬──────────────────────────────────┤
│  DomU: Linux VM   │  DomU: Android VM                 │
│  (your ECU logic) │  (HMI / IVI display)              │
├───────────────────┴──────────────────────────────────┤
│                    Xen hypervisor                      │
├───────────────────────────────────────────────────────┤
│                    Hardware (ARM SoC)                  │
└───────────────────────────────────────────────────────┘
         ↑↑ Inter-VM communication via xen-shm ↑↑
```

## Exercises

### Exercise 1 — Shared memory IPC (no hypervisor needed)
This works on any Linux machine and teaches the mechanism before you add VM complexity.

```bash
cd ipc
make
./shm_writer &     # writes "Hello from Linux VM!" to shared memory
./shm_reader       # reads and prints it
```

Study `shm_writer.c`:
- `shm_open` creates a POSIX shared memory object (like a file in RAM).
- `mmap` maps it into your process's address space.
- `sem_post` wakes the reader.

### Exercise 2 — Two QEMU VMs on a virtual network
```bash
# VM 1 (terminal 1)
qemu-system-arm -M virt -m 256M -kernel zImage \
    -netdev socket,id=n0,listen=:4444 \
    -device virtio-net-device,netdev=n0

# VM 2 (terminal 2)
qemu-system-arm -M virt -m 256M -kernel zImage \
    -netdev socket,id=n0,connect=127.0.0.1:4444 \
    -device virtio-net-device,netdev=n0

# Inside VM 1: ip addr add 192.168.100.1/24 dev eth0
# Inside VM 2: ip addr add 192.168.100.2/24 dev eth0
# Then: ping 192.168.100.1
```

### Exercise 3 — Xen config (requires a real ARM board or nested virt)
Study `config/domu-linux.cfg`. Key fields:
- `vcpus` — how many CPU cores this VM gets.
- `memory` — RAM in MB.
- `kernel` / `ramdisk` — the OS image to boot.
- `vif` — virtual network interface (connects to Dom0's bridge).

## References

- [Xen ARM guide](https://wiki.xenproject.org/wiki/Xen_ARM_with_Virtualization_Extensions)
- [KVM intro](https://www.linux-kvm.org/page/Documents)
- POSIX shared memory: `man shm_open`, `man mmap`
