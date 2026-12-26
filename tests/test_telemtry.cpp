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

    std::cout << "failures: " << failures << '\n';
    if (failures > 0)
    {
        return 1;
    }
    return 0;
}