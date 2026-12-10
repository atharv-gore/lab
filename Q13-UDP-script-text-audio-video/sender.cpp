#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
using namespace std;

int main()
{
    string name;
    cout << "Enter file name: ";
    cin >> name;

    ifstream file(name, ios::binary);
    if(!file){
        cout << "File not found";
        return 1;
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sender = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    char buffer[1024];

    while(file.read(buffer,1024) || file.gcount()>0)
    {
        int n = file.gcount();
            //sendto(socket, buffer, length, flags, destination_address, address_size);
        if(sendto(sender, buffer, n, 0,(sockaddr*)&addr, sizeof(addr)) != n){
            cout << "Sending failed";
            closesocket(sender);
            WSACleanup();
            return 1;
        }

        Sleep(1);
    }

    // Empty packet indicates end of file
    sendto(sender, "", 0, 0,(sockaddr*)&addr, sizeof(addr));

    file.close();

    cout << "File data sent";

    closesocket(sender);
    WSACleanup();

    return 0;
}