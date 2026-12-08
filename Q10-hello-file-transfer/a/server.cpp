#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Waiting for client...\n";

    //accept(server_socket, client_address, address_length);
    SOCKET client = accept(server, NULL, NULL);

    if(client == INVALID_SOCKET)
    {
        cout << "Connection failed";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    char buffer[1024] = {};
    int n = recv(client, buffer, 1023, 0);
    //recv(socket, buffer, maximum_length, flags);

    if(n > 0) cout << "Client: " << buffer << endl;
    send(client, "Hello from Server", 17, 0);

    closesocket(client);
    closesocket(server);

    WSACleanup();
    return 0;
}