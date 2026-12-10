#include <iostream>
#include <fstream>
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

    cout << "Waiting for sender...\n";

    SOCKET client = accept(server, NULL, NULL);

    if(client == INVALID_SOCKET)
    {
        closesocket(server);
        WSACleanup();
        return 1;
    }

    ofstream file("received.txt", ios::binary);

    char buffer[1024];
    int n;

    while((n = recv(client, buffer, 1024, 0)) > 0)
    {
        file.write(buffer, n);
    }

    file.close();

    if(n == 0 && file)
        cout << "File received successfully";
    else
        cout << "Transfer failed";

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}