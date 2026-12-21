#include <winsock2.h>
#include <iostream>
#include <string>
#include <sstream>
#include "sensor_reading.h"

SensorReading from_text(std::string text)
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

void print_reading(SensorReading reading)
{
    std::cout << "[" << reading.sensor_id << "] "
        << "t=" << reading.timestamp_ms << "ms "
        << "value=" << reading.value << '\n';
}

bool is_valid(SensorReading reading)
{
    return reading.value >= -40.0 && reading.value <= 125.0;
}

int main()
{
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
        }
        else
        {
            ++rejected_count;
            std::cout << "REJECTED ";
            print_reading(reading);
        }
    }

    std::cout << "Rejected " << rejected_count << " of 10 readings" << '\n';

    closesocket(sock);
    WSACleanup();
    return 0;
}