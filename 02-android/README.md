# Module 02 — Android HAL & AIDL

## Learning goals

1. Understand the Android HAL layer and why it exists.
2. Define an AIDL interface and compile it.
3. Write a stub HAL implementation in C++.
4. Call the HAL from a Java/Kotlin service via Binder IPC.

## Files

```
02-android/
├── hal/
│   ├── ISensor.hal           ← HIDL definition (legacy, for understanding)
│   └── SensorImpl.cpp        ← stub C++ implementation
├── aidl/
│   ├── ISensorService.aidl   ← AIDL interface definition
│   └── Android.bp            ← Android build system rule
└── services/
    ├── SensorService.java    ← system service that wraps the HAL
    └── SensorClient.java     ← sample client that calls the service
```

## Key concept: why does HAL exist?

Android wants to be hardware-agnostic. The same Android version must run on
phones from Samsung, Google, Qualcomm, etc. — all with different hardware.

```
Android OS (Java / framework)
        ↓  AIDL / Binder IPC
   HAL server (C++ process)     ← YOU WRITE THIS
        ↓  direct function calls
  Linux kernel driver            ← Module 01
        ↓
     Hardware
```

The HAL server is the translator. It speaks Android's language (AIDL) upward
and the kernel driver's language (ioctl, read/write) downward.

## Exercises

### Exercise 1 — Understand AIDL
Open `aidl/ISensorService.aidl`. Notice:
- It's just a Java-like interface with method signatures.
- The AIDL compiler generates both the client stub and server skeleton.
- `oneway` methods are fire-and-forget (no return value, no blocking).

### Exercise 2 — Run the stub service (on Android emulator)
```bash
# Start the Android emulator (needs Android SDK / AOSP)
emulator -avd Pixel_5_API_33 &

# Push and run the service
adb push SensorService.apk /data/local/tmp/
adb shell am start-service com.skeleton.sensor/.SensorService

# Call it from the client
adb shell am start com.skeleton.sensor/.SensorClient
adb logcat | grep Sensor
```

### Exercise 3 — Trace a Binder call
```bash
# Use binder_trace to see IPC in action
adb shell "echo 1 > /sys/kernel/debug/tracing/events/binder/enable"
adb shell "cat /sys/kernel/debug/tracing/trace_pipe" &
# Now trigger a client call and watch the trace
```

## References

- [Android HAL overview](https://source.android.com/docs/core/architecture/hal)
- [AIDL guide](https://source.android.com/docs/core/architecture/aidl)
- [Binder IPC internals](https://www.youtube.com/watch?v=Gy-0zyqA4Dw)
