#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
using namespace std;

int main()
{
    string name;

    cout << "Enter name to save file: ";
    cin >> name;

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET receiver = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(receiver, (sockaddr*)&addr, sizeof(addr));

    cout << "Waiting for file..." << endl;

    ofstream file(name, ios::binary);

    char buffer[1024];
    int n;

    while((n = recvfrom(receiver, buffer, 1024,0, NULL, NULL)) > 0)
    {
        file.write(buffer, n);
    }

    file.close();

    if(n == 0 && file)
        cout << "File reception completed";
    else
        cout << "Transfer failed";

    closesocket(receiver);
    WSACleanup();

    return 0;
}