#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

string crc(string data,string key){
    for(int i=0;i<=int(data.size()-key.size());i++){
        if(data[i]=='1'){
            for(int j=0;j<key.size();j++){
                data[i+j]=(data[i+j]==key[j])?'0':'1';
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
    addr.sin_addr.s_addr=INADDR_ANY;

    bind(s,(sockaddr*)&addr,sizeof(addr));
    listen(s,1);

    cout<<"Waiting for sender...\n";
    SOCKET client=accept(s,NULL,NULL);

    char buffer[12];
    string key="1011";

    while(true){
        int bytes=recv(client,buffer,11,0);

        if(bytes!=11)
            break;

        buffer[bytes]='\0';

        string code=buffer;
        cout<<"Received code: "<<code<<endl;

        string remainder=crc(code,key);
        cout<<"CRC remainder: "<<remainder<<endl;

        if(remainder=="000"){
            cout<<"No error detected\n";
            cout<<"Original data: "<<code.substr(0,8)<<endl;

            send(client,"ACK",1,0);
            break;
        }
        else{
            cout<<"Error detected\n";
            cout<<"Requesting retransmission...\n";

            send(client,"NAK",1,0);
        }
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}