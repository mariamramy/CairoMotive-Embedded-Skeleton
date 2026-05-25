# Module 01 — Embedded Linux

## Learning goals

1. Understand how the kernel is configured and built.
2. Write a minimal Linux kernel module (driver).
3. Boot a custom Linux image in QEMU.
4. Use shell scripts for system-level automation.

## Files

```
01-embedded-linux/
├── kernel/
│   ├── hello_module.c       ← your first kernel module
│   ├── Makefile             ← builds the .ko file
│   └── minimal.config       ← stripped-down kernel config
├── drivers/
│   ├── fake_sensor.c        ← pretends to be a temperature sensor
│   └── Makefile
└── scripts/
    ├── build-image.sh       ← cross-compile + pack a rootfs
    └── run-qemu.sh          ← launch the image in QEMU ARM
```

## Concepts to learn before touching the code

- [ ] What is a kernel module? How does `insmod` / `rmmod` work?
- [ ] What is the difference between kernel space and user space?
- [ ] What is a character device (`/dev/something`)?
- [ ] How does Yocto's `bitbake` workflow differ from a plain Makefile?

## Exercises

### Exercise 1 — Hello kernel module
```bash
cd kernel
make          # cross-compiles hello_module.ko
# then inside QEMU:
insmod hello_module.ko
dmesg | tail  # you should see "Hello from kernel module!"
rmmod hello_module
```

### Exercise 2 — Fake sensor driver
The fake sensor driver creates `/dev/fake_temp`. Read it like this:
```bash
cat /dev/fake_temp    # prints a random temperature value
```

Study `fake_sensor.c`. Notice:
- `module_init` / `module_exit` — lifecycle hooks
- `file_operations` struct — maps read/write/open to your C functions
- `copy_to_user` — the safe way to pass data from kernel to userspace

### Exercise 3 — Boot in QEMU
```bash
cd scripts
./build-image.sh      # produces rootfs.ext4 + zImage
./run-qemu.sh         # boots the image; login: root (no password)
```

## References

- [Kernel module programming guide](https://sysprog21.github.io/lkmpg/)
- [Bootlin Yocto training slides](https://bootlin.com/training/yocto/)
- `man qemu-system-arm`
