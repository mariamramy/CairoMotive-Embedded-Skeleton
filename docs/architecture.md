# Architecture overview

## The big picture

This project builds a **software-defined platform** where multiple operating systems
run simultaneously on the same hardware without interfering with each other.
Think of it like running Linux and Android as two tenants in the same apartment building —
the hypervisor is the building manager that stops them from stepping on each other.

```
┌───────────────────────────────────────────────────────┐
│  Apps / Services  (Android apps, Linux daemons)        │
├────────────────────┬──────────────────────────────────┤
│  Android VM        │  Embedded Linux VM                │
│  (AOSP/AAOS)       │  (Yocto image)                    │
├────────────────────┴──────────────────────────────────┤
│           Hypervisor  (Xen / KVM / Jailhouse)          │
├───────────────────────────────────────────────────────┤
│           Hardware  (ARM SoC / x86 board)              │
└───────────────────────────────────────────────────────┘
         ↕ Middleware (SOME/IP, DDS, shared mem)
```

## Layer 1 — Hardware

The physical board. Key concepts your team needs:
- **SoC** (System on Chip): CPU cores + peripherals in one chip.
- **Device tree (DTS)**: a file that tells the kernel what hardware exists.
  Without it, the kernel cannot find your peripherals.
- **JTAG / serial console**: how you debug when there is no OS yet.

Learning goal: know how to read a datasheet and locate the memory map.

## Layer 2 — Hypervisor

Sits between hardware and OSes. Gives each OS the illusion it owns the hardware.

**Types:**
- **Type-1 (bare-metal)**: Xen, Jailhouse. Runs directly on hardware. Used in automotive (AUTOSAR, QNX).
- **Type-2 (hosted)**: KVM (inside Linux). Easier to develop with on your laptop.

**Key concepts:**
- **VM / domain**: one isolated guest OS instance.
- **vCPU**: a virtual CPU given to a guest.
- **Paravirtualization vs hardware-assisted (HVM)**: how the guest talks to the hypervisor.
- **Inter-VM communication (IVC)**: shared memory or virtual Ethernet between guests.

Learning goal: boot two QEMU VMs from the same host and make them ping each other.

## Layer 3 — Embedded Linux VM

A stripped-down Linux tailored for the platform.

**Key concepts:**
- **Yocto / Buildroot**: build systems that produce a custom Linux image from source.
- **Kernel configuration (`.config`)**: you turn features on/off at compile time.
- **Device drivers**: kernel modules that talk to hardware. Written in C.
- **initramfs / initrd**: the tiny root filesystem that loads before the real one.
- **systemd**: the init system that starts all services in the right order.

Learning goal: cross-compile a "Hello, kernel module!" and load it on QEMU.

## Layer 4 — Android VM (AOSP / AAOS)

Android is also Linux under the hood, but with a completely different userspace.

**Key concepts:**
- **AOSP**: Android Open Source Project — the base you build on.
- **AAOS**: Android Automotive OS — the automotive variant.
- **HAL (Hardware Abstraction Layer)**: C++ interface between Android and hardware drivers.
- **AIDL**: Android Interface Definition Language — how processes talk to each other (like a contract).
- **Binder IPC**: the kernel mechanism Android uses for inter-process calls.
- **ADB**: the debug shell for Android.

Learning goal: write a stub HAL that returns a fake sensor value and call it from a Java service.

## Layer 5 — Middleware & communication

The "glue" that lets Linux and Android talk to each other (and to the network).

**SOME/IP** (Scalable service-Oriented MiddlewarE over IP):
- Automotive standard. Services advertise themselves, clients discover and call them.
- Used on Ethernet inside a car's ECU network.

**DDS** (Data Distribution Service):
- Publish/subscribe. Used heavily in robotics (ROS 2 uses DDS internally).
- Great for high-frequency sensor data.

**Shared memory IPC**:
- Fastest option. Two processes map the same physical memory.
- Needs careful synchronization (mutexes, semaphores).

Learning goal: build a server that publishes "temperature = 42°C" over SOME/IP and a client that reads it.

## Layer 6 — DevOps & containerization

How you build, test, and deploy without needing physical hardware on every developer's desk.

**Docker**: packages your build toolchain so every team member gets the same environment.
**QEMU**: emulates an ARM board on your x86 laptop.
**CI/CD (GitHub Actions)**: automatically builds and runs tests on every push.
**Cross-compilation**: building ARM binaries on your x86 machine.

Learning goal: a single `docker build` + `docker run` that compiles and boots the Linux image in QEMU.

## How the layers interact

```
Android app
   ↓ Binder IPC
Android HAL (AIDL)
   ↓ shared memory / virtual Ethernet (hypervisor IVC)
Linux daemon
   ↓ SOME/IP over Ethernet / DDS
Other ECUs or edge nodes
   ↓ CAN / Ethernet
Physical hardware
```
