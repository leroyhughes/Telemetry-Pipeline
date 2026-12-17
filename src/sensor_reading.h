#pragma once
#include <random>
#include <string>

struct SensorReading {
    std::string sensor_id;
    std::uint64_t timestamp_ms;

    double value;
};
