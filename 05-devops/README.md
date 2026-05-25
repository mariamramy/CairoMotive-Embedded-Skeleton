# Module 05 — DevOps & containerization

## Learning goals

1. Build all modules inside Docker (no host system pollution).
2. Run a CI pipeline that compiles and tests on every `git push`.
3. Understand cross-compilation and why it matters for embedded targets.
4. Use QEMU inside a container for integration testing without real hardware.

## Files

```
05-devops/
├── docker/
│   ├── Dockerfile            ← build environment with all cross-compile tools
│   └── docker-compose.yml   ← spin up multi-container test environment
├── ci/
│   └── build-and-test.sh    ← script that CI runs (also runnable locally)
└── .github/
    └── workflows/
        └── ci.yml            ← GitHub Actions pipeline definition
```

## Why Docker for embedded development?

Without Docker, every team member needs to:
- Install the exact same ARM cross-compiler version
- Install vsomeip, FastDDS, Android SDK, QEMU — all in the right versions
- Deal with "it works on my machine" problems

With Docker:
```bash
docker build -t embedded-dev .
docker run --rm embedded-dev make all     # builds everything
docker run --rm embedded-dev make test    # runs QEMU-based tests
```
Everyone gets identical results, and your CI server uses the same image.

## Exercises

### Exercise 1 — Build everything in Docker
```bash
cd 05-devops/docker
docker build -t embedded-dev .
docker run --rm -v $(pwd)/../..:/workspace embedded-dev bash -c "
    cd /workspace
    make -C 01-embedded-linux/kernel
    make -C 03-hypervisor/ipc
    cd 04-middleware/someip && mkdir -p build && cd build && cmake .. && make
"
```

### Exercise 2 — Run the pipeline locally
```bash
cd 05-devops/ci
bash build-and-test.sh
```
This is the same script GitHub Actions runs. If it passes locally, it will pass in CI.

### Exercise 3 — Understand the GitHub Actions YAML
Open `.github/workflows/ci.yml`. Notice:
- `on: push` — triggers on every push to any branch.
- `jobs.build.runs-on: ubuntu-latest` — the CI runner is a fresh Ubuntu VM.
- Each `step` is a shell command or a pre-made action.
- `actions/checkout@v4` clones your repo automatically.

### Exercise 4 — Cross-compilation
Inside the Docker container, compile the IPC demo for ARM:
```bash
docker run --rm -v $(pwd)/../..:/workspace embedded-dev bash -c "
    cd /workspace/03-hypervisor/ipc
    arm-linux-gnueabihf-gcc -o shm_writer_arm shm_writer.c -lrt -lpthread
    file shm_writer_arm    # should say 'ELF 32-bit ARM'
"
```

## References

- [GitHub Actions docs](https://docs.github.com/en/actions)
- [Docker for embedded](https://www.docker.com/blog/docker-for-embedded-development/)
- [QEMU user-mode emulation](https://www.qemu.org/docs/master/user/main.html)
