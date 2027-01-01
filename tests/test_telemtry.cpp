#include <iostream>
#include <string>
#include "sensor_reading.h"

int failures = 0;

void check (bool passed, std::string name)
{
    if (passed)
    {
        std::cout << "Pass: " << name << '\n';
    }
    else
    {
        std::cout << "Fail: " << name << '\n';
        ++failures;
    }
}
int main ()
{
    check(is_valid(SensorReading{"temp-01", 1000, 20.0}), "20.0 is valid");
    check(!is_valid(SensorReading{"temp-01", 1000, 999.0}), "999 is rejected");
    check(is_valid(SensorReading{"temp-01",1000,-40.0 }), "-40.0 is valid");
    check(is_valid(SensorReading{"temp-01", 1000, 125.0}), "125.0 is valid");
    check(!is_valid(SensorReading{"temp-01", 1000, -40.1}), "-40.1 is rejected");
    check(!is_valid(SensorReading{"temp-01", 1000, 125.1}), "125.1 is rejected");
    check(is_valid(SensorReading{"temp-01", 1000, -10.0}), "-10.0 is valid");

    SensorReading original{"temp-01", 1000, 20.5};
    std::string text = to_text(original);
    SensorReading back = from_text(text);
    check(back.sensor_id == "temp-01", "round trip keeps sensor_id");
    check(back.timestamp_ms == 1000, "round trip keeps timestamp_ms");
    check(back.value == 20.5, "round trip keeps value");

    Stats stats;
    add_to_stats(stats, 10.0);
    add_to_stats(stats, 20.0);
    add_to_stats(stats, 30.0);
    check(stats.valid_count == 3, "stats counts 3 readings");
    check (average(stats)== 20.0, "average is 20");
    check (stats.min_value== 10.0 , "min is 10");
    check(stats.max_value== 30.0, "max is 30");

    std::cout << "failures: " << failures << '\n';
    if (failures > 0)
    {
        return 1;
    }
    return 0;
}