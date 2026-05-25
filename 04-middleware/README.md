# Module 04 — Middleware & communication

## Learning goals

1. Understand service-oriented communication (SOME/IP).
2. Understand publish/subscribe communication (DDS).
3. Run a working SOME/IP server and client using vsomeip.
4. Run a working DDS publisher and subscriber using FastDDS.

## Files

```
04-middleware/
├── someip/
│   ├── server.cpp            ← SOME/IP service that publishes temperature
│   ├── client.cpp            ← SOME/IP client that reads it
│   ├── someip.json           ← vsomeip configuration
│   └── CMakeLists.txt
├── dds/
│   ├── publisher.cpp         ← DDS publisher (sensor data)
│   ├── subscriber.cpp        ← DDS subscriber
│   ├── Temperature.idl       ← data type definition
│   └── CMakeLists.txt
└── shm-ipc/
    ← (see module 03 — same concept, already covered)
```

## SOME/IP vs DDS — when to use which

| | SOME/IP | DDS |
|---|---|---|
| **Model** | Service-oriented (like REST but for ECUs) | Publish/subscribe |
| **Used in** | Automotive (AUTOSAR, COVESA) | Robotics (ROS 2), defence |
| **Discovery** | SD (Service Discovery) broadcasts | DDS discovery protocol |
| **Best for** | Calling methods on remote ECUs | Streaming high-frequency data |
| **Open impl.** | vsomeip (COVESA) | FastDDS (eProsima) |

In your project you will likely use SOME/IP for control/command messages
and DDS (or shared memory) for high-bandwidth sensor streams.

## Exercises

### Exercise 1 — Build the SOME/IP demo
```bash
# Install vsomeip
sudo apt install libsomeip-dev   # or build from source

cd someip
mkdir build && cd build
cmake .. && make

# Terminal 1: run the server
VSOMEIP_CONFIGURATION=../someip.json ./server

# Terminal 2: run the client
VSOMEIP_CONFIGURATION=../someip.json ./client
```

You should see the client printing temperature values every second.

### Exercise 2 — Trace the SOME/IP SD packets
```bash
# Run both server and client, then in a third terminal:
tcpdump -i lo -n udp port 30490   # SD packets use port 30490
```
You can see the OfferService and FindService messages — this is how
SOME/IP services discover each other without a central broker.

### Exercise 3 — Build the DDS demo
```bash
# Install FastDDS
# See: https://fast-dds.docs.eprosima.com/en/latest/installation/binaries.html

cd dds
mkdir build && cd build
cmake .. && make

# Terminal 1
./publisher

# Terminal 2
./subscriber
```

### Exercise 4 — Wireshark DDS traffic
```bash
# FastDDS uses RTPS protocol over UDP multicast
tcpdump -i lo -n udp multicast
```

## References

- [vsomeip documentation](https://github.com/COVESA/vsomeip)
- [FastDDS getting started](https://fast-dds.docs.eprosima.com/en/latest/)
- [AUTOSAR SOME/IP spec](https://www.autosar.org/fileadmin/user_upload/standards/foundation/19-11/AUTOSAR_PRS_SOMEIPProtocol.pdf)
