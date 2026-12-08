#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(client, (sockaddr*)&addr, sizeof(addr)) != 0)
    {
        cout << "Connection failed";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    string message;

    cout << "Arithmetic: +, -, *, /" << endl;
    cout << "Trigonometry: sin, cos, tan" << endl;

    cout << "Enter expression: ";
    getline(cin, message);

    send(client, message.c_str(), message.size(), 0);

    char buffer[1024] = {};
    recv(client, buffer, 1023, 0);

    cout << "Result: " << buffer << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}