#include <winsock2.h>
#include <iostream>
#include <string>

int main()
{
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (result != 0)
    {
        std::cout << "WSAStartup failed with error: " << WSAGetLastError() << '\n';
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET)
    {
        std::cout << "socket failed with error: " << WSAGetLastError() <<'\n';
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

    char buffer[512];

    int bytes = recvfrom(sock,buffer, sizeof(buffer), 0, nullptr, nullptr);
    if (bytes == SOCKET_ERROR)
    {
        std::cout << "recvfrom failed" << '\n';
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::string message(buffer, bytes);
    std::cout << "Received: " << message << '\n';


    closesocket(sock);
    WSACleanup();
    return 0;
}
