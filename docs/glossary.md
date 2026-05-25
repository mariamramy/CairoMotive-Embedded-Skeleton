# Glossary

| Term | What it means |
|------|---------------|
| **ADB** | Android Debug Bridge — shell access to an Android device/emulator |
| **AIDL** | Android Interface Definition Language — defines IPC contracts between Android processes |
| **AOSP** | Android Open Source Project — the open-source base of Android |
| **AAOS** | Android Automotive OS — AOSP variant for in-vehicle infotainment |
| **Binder** | Android's kernel-level IPC mechanism — how apps talk to services |
| **BSP** | Board Support Package — hardware-specific code (drivers, device trees) for a specific board |
| **CAN bus** | Controller Area Network — serial bus used to connect ECUs in a car |
| **Cross-compilation** | Building code for a different CPU architecture than the one you're on (e.g. ARM on x86) |
| **DDS** | Data Distribution Service — publish/subscribe middleware, used in ROS 2 |
| **Device tree** | A file (`.dts`) describing hardware layout so the kernel can find peripherals |
| **Domain** | Xen's word for a VM. Dom0 = privileged management domain. DomU = guest. |
| **ECU** | Electronic Control Unit — a microcontroller/computer inside a vehicle |
| **FastDDS** | eProsima's open-source DDS implementation (used in ROS 2) |
| **HAL** | Hardware Abstraction Layer — Android's interface between the OS and hardware drivers |
| **HVM** | Hardware-assisted VM — guest runs native instructions; hypervisor only intercepts sensitive ops |
| **Hypervisor** | Software that creates and manages virtual machines |
| **initramfs** | Initial RAM filesystem loaded by the kernel before mounting the real root FS |
| **IPC** | Inter-Process Communication — any mechanism for processes to exchange data |
| **IVC** | Inter-VM Communication — IPC across VM boundaries (e.g. via shared memory in hypervisor) |
| **JTAG** | Hardware debugging interface — lets you halt CPUs and inspect memory at the chip level |
| **KVM** | Kernel-based Virtual Machine — Linux kernel hypervisor, uses hardware-assisted virtualisation |
| **Paravirtualization** | Guest OS knows it's virtualised and uses hypercalls instead of hardware instructions |
| **QEMU** | Open-source machine emulator — can emulate ARM, RISC-V, etc. on your x86 laptop |
| **ROS 2** | Robot Operating System 2 — robotics middleware built on DDS |
| **SELinux** | Security-Enhanced Linux — mandatory access control used heavily in Android |
| **SoC** | System on Chip — CPU + GPU + peripherals integrated on one die (e.g. Raspberry Pi's BCM2711) |
| **SOME/IP** | Scalable service-Oriented MiddlewarE over IP — automotive Ethernet middleware |
| **systemd** | Modern Linux init system and service manager |
| **TSN** | Time-Sensitive Networking — Ethernet extensions for deterministic (real-time) latency |
| **vCPU** | Virtual CPU — a logical CPU core given to a VM |
| **vsomeip** | Open-source SOME/IP implementation by the COVESA project |
| **Xen** | Open-source Type-1 hypervisor, widely used in automotive and cloud |
| **Yocto** | Build framework for creating custom embedded Linux distributions from source |
