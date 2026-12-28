#include "Network.h"

bool setupWinSock(WSADATA& data)
{
    WORD version{ MAKEWORD(2, 2) };
    int wsOk{ WSAStartup(version, &data) };
    if (wsOk != 0) {
        std::cout << "cant start winsock " << wsOk;
        return false;
    }
    return true;
}

bool setupServer(sockaddr_in& server, const std::string& ipAddr, uint16_t port)
{
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    return inet_pton(AF_INET, ipAddr.c_str(), &server.sin_addr) == 1;
}

void cleanup(SOCKET& out)
{
    closesocket(out);
    WSACleanup();
}


void ClientNetwork::sendPayload()
{
    WSADATA data{};
    
    if (!setupWinSock(data))
    {
        return;
    }

    sockaddr_in server{};
    if (!setupServer(server, m_ipAddr, m_port))
    {
        return;
    }

    SOCKET out = socket(AF_INET, SOCK_DGRAM, 0);
    
    std::string payload{};



    cleanup(out);
}