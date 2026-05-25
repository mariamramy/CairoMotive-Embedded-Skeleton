// server.cpp — SOME/IP service using vsomeip.
//
// This service:
//   1. Registers a SOME/IP service (ID 0x1234, instance 0x5678)
//   2. Exposes one method: GET_TEMPERATURE (method ID 0x0421)
//   3. Sends an event (cyclic notification) every 1 second
//
// Clients discover this service via SOME/IP Service Discovery (SD)
// — no hardcoded IP addresses needed!
//
// Compile: cmake + make (see CMakeLists.txt)
// Run:     VSOMEIP_CONFIGURATION=someip.json ./server

#include <vsomeip/vsomeip.hpp>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <memory>

// SOME/IP identifiers — must match the client and the JSON config
static constexpr vsomeip::service_t SERVICE_ID   = 0x1234;
static constexpr vsomeip::instance_t INSTANCE_ID = 0x5678;
static constexpr vsomeip::method_t  METHOD_GET_TEMP = 0x0421;
static constexpr vsomeip::event_t   EVENT_TEMP   = 0x8001;
static constexpr vsomeip::eventgroup_t EVENTGROUP = 0x0001;

class TemperatureServer {
public:
    TemperatureServer() {
        // vsomeip runtime manages all SOME/IP internals
        app_ = vsomeip::runtime::get()->create_application("TemperatureServer");
    }

    void run() {
        app_->init();

        // Register handler for incoming GET_TEMPERATURE requests
        app_->register_message_handler(
            SERVICE_ID, INSTANCE_ID, METHOD_GET_TEMP,
            [this](const std::shared_ptr<vsomeip::message>& req) {
                handleGetTemperature(req);
            });

        // Register the event (for cyclic notifications)
        std::set<vsomeip::eventgroup_t> groups = {EVENTGROUP};
        app_->offer_event(SERVICE_ID, INSTANCE_ID, EVENT_TEMP,
                          groups,
                          vsomeip::event_type_e::ET_FIELD,
                          std::chrono::milliseconds::zero(),
                          false, true, nullptr,
                          vsomeip::reliability_type_e::RT_UNKNOWN);

        // Advertise the service on the network (triggers SD OfferService)
        app_->offer_service(SERVICE_ID, INSTANCE_ID);

        // Start a thread that fires the cyclic event every second
        std::thread notifier([this]() {
            while (true) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
                sendTemperatureEvent();
            }
        });
        notifier.detach();

        std::cout << "TemperatureServer: running, waiting for clients...\n";
        app_->start();  // blocks until stopped
    }

private:
    std::shared_ptr<vsomeip::application> app_;

    float getFakeTemperature() {
        return 20.0f + (float)(rand() % 60);
    }

    // Handle a synchronous request-response call
    void handleGetTemperature(const std::shared_ptr<vsomeip::message>& req) {
        float temp = getFakeTemperature();
        std::cout << "Server: GET_TEMPERATURE request → responding with " << temp << " C\n";

        // Build a response message
        auto resp = vsomeip::runtime::get()->create_response(req);
        auto payload = vsomeip::runtime::get()->create_payload();

        // Serialise the float into bytes (little-endian)
        std::vector<vsomeip::byte_t> bytes(sizeof(float));
        memcpy(bytes.data(), &temp, sizeof(float));
        payload->set_data(bytes);
        resp->set_payload(payload);

        app_->send(resp);
    }

    // Send a cyclic notification event (no client needs to ask)
    void sendTemperatureEvent() {
        float temp = getFakeTemperature();
        std::cout << "Server: firing EVENT_TEMP = " << std::fixed
                  << std::setprecision(1) << temp << " C\n";

        auto payload = vsomeip::runtime::get()->create_payload();
        std::vector<vsomeip::byte_t> bytes(sizeof(float));
        memcpy(bytes.data(), &temp, sizeof(float));
        payload->set_data(bytes);

        app_->notify(SERVICE_ID, INSTANCE_ID, EVENT_TEMP, payload);
    }
};

int main() {
    TemperatureServer srv;
    srv.run();
    return 0;
}
