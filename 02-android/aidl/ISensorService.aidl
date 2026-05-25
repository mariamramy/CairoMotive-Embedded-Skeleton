// ISensorService.aidl
// 
// This file defines the contract between Android clients and our sensor HAL.
// The AIDL compiler (run by the build system) will generate:
//   - ISensorService.java     (client stub — call methods like normal Java)
//   - ISensorService.Stub.java (server skeleton — extend this in your service)
//
// Key concepts:
//   - Every method crosses a process boundary via Binder IPC.
//   - Primitive types (int, float, boolean) are passed by value.
//   - Parcelable objects are serialised across the boundary.
//   - oneway = asynchronous, no return, no exception propagation.

package com.skeleton.sensor;

// The interface our HAL service exposes to Android framework clients
interface ISensorService {

    // Get the current temperature reading in Celsius.
    // Returns -999.0 if the sensor is unavailable.
    float getTemperature();

    // Get the current humidity reading in percent (0–100).
    float getHumidity();

    // Check whether the sensor hardware is present and responding.
    boolean isSensorReady();

    // Register a callback that fires every time a new reading is available.
    // The client implements IReadingCallback; we store a reference and call it.
    void registerCallback(IReadingCallback cb);

    // Fire-and-forget: ask the sensor to recalibrate.
    // oneway means the caller does NOT block waiting for this to complete.
    oneway void requestCalibration();
}
