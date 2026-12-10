#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
using namespace std;

int main(){
    string name;
    cout<<"Enter name to save file: ";
    cin>>name;

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM,0);
    sockaddr_in addr = {};
    addr.sin_family=AF_INET;
    addr.sin_port =htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout<<"Waiting for the sender... "<<endl;

    SOCKET client = accept(server, NULL, NULL);
    if(client == INVALID_SOCKET){
        closesocket(server);
        WSACleanup();
        return 1;
    }


    ofstream file(name, ios::binary);
    char buffer[1024];
    int n = recv(client, buffer, 1024, 0);

    while(n>0){
        file.write(buffer, n);
    }
    file.close();

    if(n == 0 && file) cout<< "File received successfully.";
    else cout<<"Transfer failed.";


    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}