#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

string crc(string data,string key){
    for(int i=0;i<=int(data.size()-key.size());i++){
        if(data[i]=='1'){
            for(int j=0;j<key.size();j++){
                if(data[i+j]==key[j]){
                    data[i+j]='0';
                }
                else{
                    data[i+j]='1';
                }
            }
        }
    }
    return data.substr(data.size()-key.size()+1); //last 3bis e.g 11-4+1 from 9-10-11
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    SOCKET s=socket(AF_INET,SOCK_STREAM,0);

    sockaddr_in addr={};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);

    string ip;
    cout<<"Enter receiver IP: ";
    cin>>ip;

    addr.sin_addr.s_addr=inet_addr(ip.c_str());

    if(connect(s,(sockaddr*)&addr,sizeof(addr))==SOCKET_ERROR){
        cout<<"Connection failed\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    string data,key="1011";

    cout<<"Enter 8-bit binary data: ";
    cin>>data;

    if(data.size()!=8){
        cout<<"Invalid input\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    string remainder=crc(data+"000",key);
    string code=data+remainder;

    cout<<"CRC remainder: "<<remainder<<endl;
    cout<<"Original code: "<<code<<endl;

    string receivedCode=code;

    int error;
    cout<<"Enter error position (0 for no error): ";
    cin>>error;

    if(error>=1 && error<=11){
        if(receivedCode[error-1]=='0')
            receivedCode[error-1]='1';
        else
            receivedCode[error-1]='0';
    }

    cout<<"Transmitted code: "<<receivedCode<<endl;

    send(s,receivedCode.c_str(),11,0);

    char ack;
    if(recv(s,&ack,1,0)==1){
        if(ack=='N'){
            cout<<"Error detected. Resending original code...\n";
            send(s,code.c_str(),11,0);
            recv(s,&ack,1,0);
        }

        if(ack=='A')
            cout<<"Data received successfully\n";
    }

    closesocket(s);
    WSACleanup();
    return 0;
}

/*
send(socket,buffer,length,flags);
recv(socket,buffer,length,flags);
*/