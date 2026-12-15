#include <cstdint>
#include <iostream>
#include <string>
#include <random>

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
bool is_valid(SensorReading reading) {
    return reading.value >= -40.0 && reading.value <= 125.0;
}
void print_header()
{
    std::cout << "---telemetry stream---" << '\n';
}


int main() {
    print_header();
    std::mt19937 rng{42};
    std::normal_distribution<double> noise{0.0, 0.2};
    std::uint64_t rejected_count = 0;
    for (std::uint64_t i = 0; i < 10; ++i) {
        SensorReading reading{"temp-01", 1000 + i * 200, 20.0 + i * 0.5 + noise(rng)};
        if (i == 2 || i == 6){
            reading.value = 999.0;
        }
        if (is_valid(reading)) {
            print_reading(reading);
        } else {
            ++rejected_count;
            std::cout << "REJECTED ";
            print_reading(reading);
        }
    }
    std::cout << "Rejected " << rejected_count << " of 10 readings" << '\n';

    return 0;
}