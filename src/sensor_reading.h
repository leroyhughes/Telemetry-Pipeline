#pragma once
#include <random>
#include <string>
#include <sstream>

struct SensorReading {
    std::string sensor_id;
    std::uint64_t timestamp_ms;

    double value;
};

inline std::string to_text(SensorReading reading)
{
    std::string text = reading.sensor_id + "," + std::to_string(reading.timestamp_ms) + "," + std::to_string(
        reading.value);
    return text;
}

inline SensorReading from_text(std::string text)
{
    std::stringstream ss(text);
    std::string id_text;
    std::string time_text;
    std::string value_text;

    std::getline(ss, id_text, ',');
    std::getline(ss, time_text, ',');
    std::getline(ss, value_text, ',');

    SensorReading reading{id_text, std::stoull(time_text), std::stod(value_text)};
    return reading;
}

inline bool is_valid(SensorReading reading)
{
    return reading.value >= -40.0 && reading.value <= 125.0;
}