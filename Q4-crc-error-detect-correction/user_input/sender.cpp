#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

string crc(string data,string key){
    for(int i=0;i<=int(data.size()-key.size());i++){
        if(data[i]=='1'){
            for(int j=0;j<key.size();j++){
                if(data[i+j]==key[j])
                    data[i+j]='0';
                else
                    data[i+j]='1';
            }
        }
    }
    return data.substr(data.size()-key.size()+1);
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

    string data,key;

    cout<<"Enter binary data: ";
    cin>>data;

    cout<<"Enter generator: ";
    cin>>key;

    if(key.size()<2 || key.front()!='1' || key.back()!='1' ||
       data.find_first_not_of("01")!=string::npos ||
       key.find_first_not_of("01")!=string::npos){
        cout<<"Invalid input\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int r=key.size()-1;

    string remainder=crc(data+string(r,'0'),key);
    string code=data+remainder;

    cout<<"CRC remainder: "<<remainder<<endl;
    cout<<"Original code: "<<code<<endl;

    string transmitted=code;

    int error;
    cout<<"Enter error position (0 for no error): ";
    cin>>error;

    if(error>=1 && error<=code.size()){
        if(transmitted[error-1]=='0')
            transmitted[error-1]='1';
        else
            transmitted[error-1]='0';
    }

    cout<<"Transmitted code: "<<transmitted<<endl;

    string msg=key+" "+transmitted+"\n";
    send(s,msg.c_str(),msg.size(),0);

    char ack;

    if(recv(s,&ack,1,0)==1){
        if(ack=='N'){
            cout<<"Error detected. Resending...\n";

            msg=key+" "+code+"\n";
            send(s,msg.c_str(),msg.size(),0);

            if(recv(s,&ack,1,0)!=1)
                ack='N';
        }

        if(ack=='A')
            cout<<"Data received successfully\n";
    }

    closesocket(s);
    WSACleanup();
    return 0;
}