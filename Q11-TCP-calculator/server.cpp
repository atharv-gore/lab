#include <iostream>
#include <winsock2.h>
#include <cmath>
#include <sstream>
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
    cout << "Waiting for client..." << endl;

    SOCKET client = accept(server, NULL, NULL);
    
    char buffer[1024] = {};
    recv(client, buffer, 1023, 0);

    stringstream ss(buffer);
    
    string op;
    double a = 0, b = 0, result = 0;
    ss >> op >> a >> b;

    double rad = a * 3.141592653589793 / 180;

    // Arithmetic
    if(op == "+")
        result = a+b;
    else if(op == "-")
        result = a-b;
    else if(op == "*")
        result = a*b;
    else if(op == "/" && b != 0)
        result = a/b;

    // Trigonometry
    else if(op == "sin")
        result = sin(rad);
    else if(op == "cos")
        result = cos(rad);
    else if(op == "tan" && abs(cos(rad)) > 0.00000001)
        result = tan(rad);
    else
    {
        send(client, "Invalid calculation", 19, 0);

        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 0;
    }

    string reply = to_string(result);

    cout << "Result: " << reply << endl;

    send(client, reply.c_str(), reply.size(), 0);

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}