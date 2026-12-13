#include <cstdint>
#include <iostream>
#include <string>

struct SensorReading {
    std::string sensor_id;
    std::uint64_t timestamp_ms;
    double value;
};

int main() {
    SensorReading reading{"batt-01", 2500, 12.6};

    std::cout << "[" << reading.sensor_id << "]"
    << "t=" << reading.timestamp_ms << "ms "
    << "value=" << reading.value << "\n";

    return 0;
}