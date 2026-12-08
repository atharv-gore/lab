#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
using namespace std;

int main(){
    string name;
    cout<< "Enter file name: ";
    cin >> name;

    ifstream file(name, ios::binary);
    if(!file){
        cout<<"File not found";
        return 1;
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET client = socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(client, (sockaddr*)&addr, sizeof(addr)) !=0){
        cout<<"Connection failed.";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    while(file.read(buffer,1024) || file.gcount() >0){
        int n= file.gcount();
        int total = 0;

        while(total < n){
            int sent = send(client, buffer+total,n-total,0);
            if(sent <=0){
                cout<<"Trasfer Failed.";
                closesocket(client);
                WSACleanup();
                return 1;
            }   
            total += sent;
        }
    }

    bool success = file.eof() && !file.bad();
    file.close();
    shutdown(client, SD_SEND);

    if(success) cout<<"File sent successfully.";
    else cout <<"File reading failed.";

    closesocket(client);
    WSACleanup();

    return 0;
}
