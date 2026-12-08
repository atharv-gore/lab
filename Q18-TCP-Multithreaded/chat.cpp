#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

DWORD WINAPI sendMsg(LPVOID arg){
    SOCKET s=*(SOCKET*)arg;
    string msg;

    while(getline(cin,msg)){
        if(msg=="exit") break;
        send(s,msg.c_str(),msg.size(),0);
    }

    shutdown(s,SD_SEND);
    return 0;
}

DWORD WINAPI receiveMsg(LPVOID arg){
    SOCKET s=*(SOCKET*)arg;
    char buffer[1024];

    while(true){
        int n=recv(s,buffer,1023,0);

        if(n<=0){
            cout<<"\nPeer disconnected\n";
            break;
        }

        buffer[n]='\0';
        cout<<"Peer: "<<buffer<<endl;
    }

    return 0;
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    SOCKET s=socket(AF_INET,SOCK_STREAM,0);
    SOCKET peer;

    sockaddr_in addr={};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);

    int choice;
    cout<<"1. Server\n2. Client\nEnter choice: ";
    cin>>choice;

    if(choice==1){
        addr.sin_addr.s_addr=INADDR_ANY;

        bind(s,(sockaddr*)&addr,sizeof(addr));
        listen(s,1);

        cout<<"Waiting for peer...\n";
        peer=accept(s,NULL,NULL);
    }
    else{
        string ip;
        cout<<"Enter server IP: ";
        cin>>ip;

        addr.sin_addr.s_addr=inet_addr(ip.c_str());

        if(connect(s,(sockaddr*)&addr,sizeof(addr))==SOCKET_ERROR){
            cout<<"Connection failed\n";
            closesocket(s);
            WSACleanup();
            return 1;
        }

        peer=s;
    }

    if(peer==INVALID_SOCKET){
        cout<<"Connection failed\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cin.ignore(); //clear buffer (if any newline character)
    cout<<"Connected! Type exit to quit.\n";

    HANDLE t1=CreateThread(NULL,0,sendMsg,&peer,0,NULL);
    HANDLE t2=CreateThread(NULL,0,receiveMsg,&peer,0,NULL);

    WaitForSingleObject(t1,INFINITE);
    WaitForSingleObject(t2,INFINITE);

    //resource cleanup
    CloseHandle(t1);
    CloseHandle(t2);

    closesocket(peer);
    if(choice==1) closesocket(s);

    WSACleanup();
    return 0;
}