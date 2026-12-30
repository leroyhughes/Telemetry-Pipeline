#include <winsock2.h>
#include <fstream>
#include <iostream>
#include <string>
#include "sensor_reading.h"

void print_reading(SensorReading reading)
{
    std::cout << "[" << reading.sensor_id << "] "
        << "t=" << reading.timestamp_ms << "ms "
        << "value=" << reading.value << '\n';
}

int main()
{
    std::ofstream file ("readings.csv");
    if (!file) {
        std::cout << "Could not open file" << '\n';
        return 1;
    }
    file << "sensor_id,timestamp_ms,value" << '\n';

    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (result != 0)
    {
        std::cout << "WSAStartup failed with error: " << result << '\n';
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET)
    {
        std::cout << "socket failed with error: " << WSAGetLastError() << '\n';
        WSACleanup();
        return 1;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int bind_result = bind(sock, (SOCKADDR*)&addr, sizeof(addr));
    if (bind_result == SOCKET_ERROR)
    {
        std::cout << "bind failed with error: " << WSAGetLastError() << '\n';
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::cout << "Receiver Started" << '\n';
    std::cout << "Listening on Port 5000" << '\n';
    std::uint64_t rejected_count = 0;
    double total = 0.0;
    std::uint64_t valid_count = 0;
    double min_value = 125.0;
    double max_value = -40.0;

    char buffer[512];

    for (std::uint64_t i = 0; i < 10; ++i)
    {
        int bytes = recvfrom(sock, buffer, sizeof(buffer), 0, nullptr, nullptr);
        if (bytes == SOCKET_ERROR)
        {
            std::cout << "recvfrom failed" << '\n';
            closesocket(sock);
            WSACleanup();
            return 1;
        }

        std::string message(buffer, bytes);
        SensorReading reading = from_text(message);
        if (is_valid(reading))
        {
            print_reading(reading);
            file << to_text(reading) << '\n';
            total += reading.value;
            valid_count++;
            if (reading.value < min_value) {
                min_value = reading.value;
            }
            if (reading.value > max_value) {
                max_value = reading.value;
            }
        }
        else
        {
            ++rejected_count;
            std::cout << "REJECTED ";
            print_reading(reading);
        }
    }

    std::cout << "Rejected " << rejected_count << " of 10 readings" << '\n';
        if (valid_count > 0) {
            std::cout << "Average: " << total / valid_count << '\n';
            std::cout << "Min: " << min_value << '\n';
            std::cout << "Max: " << max_value << '\n';
        }

    closesocket(sock);
    WSACleanup();
    return 0;
}