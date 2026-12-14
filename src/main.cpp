#include <cstdint>
#include <iostream>
#include <string>

struct SensorReading {
    std::string sensor_id;
    std::uint64_t timestamp_ms;
    double value;
};
void print_reading(SensorReading reading)
{
    std::cout << "[" << reading.sensor_id << "] "
                  << "t=" << reading.timestamp_ms << "ms "
                  << "value=" << reading.value << '\n';
}

void print_header()
{
    std::cout << "---telemetry stream---" << '\n';
}

int main() {
    print_header();
    for (std::uint64_t i = 0; i < 10; ++i) {
        SensorReading reading{"temp-01", 1000 + i * 200, 20.0 + i * 0.5};
        print_reading(reading);
    }

    return 0;
}