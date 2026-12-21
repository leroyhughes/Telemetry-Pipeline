#include <winsock2.h>
#include <cstdint>
#include <iostream>
#include <string>
#include <random>
#include "sensor_reading.h"

void print_header()
{
    std::cout << "---telemetry stream---" << '\n';
}


std::string to_text(SensorReading reading)
{
    std::string text = reading.sensor_id + "," + std::to_string(reading.timestamp_ms) + "," + std::to_string(
        reading.value);
    return text;
}


int main()
{
    print_header();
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
    sockaddr_in dest_addr{};
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(5000);
    dest_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    std::mt19937 rng{42};
    std::normal_distribution<double> noise{0.0, 0.2};
    for (std::uint64_t i = 0; i < 10; ++i)
    {
        SensorReading reading{"temp-01", 1000 + i * 200, 20.0 + i * 0.5 + noise(rng)};
        if (i == 2 || i == 6)
        {
            reading.value = 999.0;
        }

        std::string message = to_text(reading);
        int sent = sendto(sock, message.c_str(), (int)message.size(), 0, (SOCKADDR*)&dest_addr, sizeof(dest_addr));
        if (sent == SOCKET_ERROR)
        {
            std::cout << "sendto failed with error: " << WSAGetLastError() << '\n';
            closesocket(sock);
            WSACleanup();
            return 1;
        }
        std::cout << "Sent: " << message << '\n';
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}
