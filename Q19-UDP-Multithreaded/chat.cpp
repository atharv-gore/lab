#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

SOCKET s;
sockaddr_in peer={};

DWORD WINAPI sendMsg(LPVOID arg){
    string msg;

    while(getline(cin,msg)){
        sendto(s,msg.c_str(),msg.size(),0,(sockaddr*)&peer,sizeof(peer));

        if(msg=="exit")
            break;
    }
    return 0;
}

DWORD WINAPI receiveMsg(LPVOID arg){
    char buffer[1024];
    sockaddr_in sender;
    int len=sizeof(sender);

    while(true){
        int n=recvfrom(s,buffer,1023,0,(sockaddr*)&sender,&len);
        if(n<0)break; // valid for n==0 empty datagram

        buffer[n]='\0';

        if(string(buffer)=="exit"){
            cout<<"Peer disconnected\n";
            break;
        }

        cout<<"Peer: "<<buffer<<endl;
    }
    return 0;
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    s=socket(AF_INET,SOCK_DGRAM,0);

    sockaddr_in addr={};
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=INADDR_ANY;

    int localPort,peerPort;
    string ip;

    cout<<"Enter local port: ";
    cin>>localPort;

    addr.sin_port=htons(localPort);

    if(bind(s,(sockaddr*)&addr,sizeof(addr))==SOCKET_ERROR){
        cout<<"Binding failed\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout<<"Enter peer IP: ";
    cin>>ip;

    cout<<"Enter peer port: ";
    cin>>peerPort;

    //configure destination
    peer.sin_family=AF_INET;
    peer.sin_port=htons(peerPort);
    peer.sin_addr.s_addr=inet_addr(ip.c_str());

    cin.ignore();
    cout<<"Chat started! Type exit to quit\n";

    HANDLE t1=CreateThread(NULL,0,sendMsg,NULL,0,NULL);
    HANDLE t2=CreateThread(NULL,0,receiveMsg,NULL,0,NULL);

    WaitForSingleObject(t1,INFINITE);
    WaitForSingleObject(t2,INFINITE);

    CloseHandle(t1);
    CloseHandle(t2);

    closesocket(s);
    WSACleanup();
    return 0;
}