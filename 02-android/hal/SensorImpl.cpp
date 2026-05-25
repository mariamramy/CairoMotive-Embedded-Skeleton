// SensorImpl.cpp — Stub HAL implementation.
//
// In a real project this would:
//   - Open /dev/fake_temp (the driver from module 01)
//   - Read actual sensor data
//   - Use ioctl() for more complex commands
//
// Here we return hardcoded values so the team can learn the HAL
// layer structure without needing real hardware.
//
// Concepts demonstrated:
//   - HAL server process structure
//   - How C++ implements an AIDL-generated interface
//   - Death recipient (detecting when a client process dies)

#include <android/hardware/sensors/2.0/ISensors.h>
#include <hidl/HidlTransportSupport.h>
#include <utils/Log.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstdlib>

#define LOG_TAG "FakeSensorHAL"

using android::hardware::sensors::V2_0::ISensors;
using android::hardware::Return;
using android::hardware::Void;

// Our concrete HAL implementation class
class FakeSensorHAL : public ISensors {
public:
    FakeSensorHAL() {
        ALOGI("FakeSensorHAL: initialising");
        // TODO: open the kernel driver here
        //   fd_ = open("/dev/fake_temp", O_RDONLY);
    }

    ~FakeSensorHAL() {
        ALOGI("FakeSensorHAL: shutting down");
        // TODO: close(fd_);
    }

    // --- ISensors methods ---

    Return<void> getSensorsList(getSensorsList_cb cb) override {
        // Return a fake sensor list to the framework
        hidl_vec<SensorInfo> sensors(1);
        sensors[0].sensorHandle = 1;
        sensors[0].name         = "Fake Temperature Sensor";
        sensors[0].vendor       = "SkeletonTeam";
        sensors[0].version      = 1;
        sensors[0].type         = SensorType::TEMPERATURE;
        sensors[0].maxRange     = 125.0f;   // °C
        sensors[0].resolution   = 0.1f;
        sensors[0].power        = 0.5f;     // mA
        sensors[0].minDelay     = 100000;   // 10 Hz in microseconds
        cb(sensors);
        return Void();
    }

    Return<Result> setOperationMode(OperationMode mode) override {
        ALOGI("FakeSensorHAL: setOperationMode(%d)", (int)mode);
        // TODO: pass to kernel driver
        return Result::OK;
    }

    Return<Result> activate(int32_t sensorHandle, bool enabled) override {
        ALOGI("FakeSensorHAL: activate(handle=%d, enabled=%d)", sensorHandle, enabled);
        // TODO: start/stop data collection in the driver
        return Result::OK;
    }

    // TODO: implement poll(), batch(), flush() for real data streaming

private:
    int fd_ = -1;   // file descriptor for the kernel driver

    float readTemperatureFromDriver() {
        // Stub: in reality, read from fd_
        return 20.0f + (float)(rand() % 60);   // 20–80 °C
    }
};

// HAL entry point — called by the Android service manager to instantiate us
extern "C" ISensors* HIDL_FETCH_ISensors(const char* /* name */) {
    return new FakeSensorHAL();
}
