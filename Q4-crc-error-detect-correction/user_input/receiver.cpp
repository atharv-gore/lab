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
    addr.sin_addr.s_addr=INADDR_ANY;

    bind(s,(sockaddr*)&addr,sizeof(addr));
    listen(s,1);

    cout<<"Waiting for sender...\n";

    SOCKET client=accept(s,NULL,NULL);

    while(true){
        string msg="";
        char ch;

        while(recv(client,&ch,1,0)==1 && ch!='\n'){
            msg+=ch;
        }

        if(msg.empty())
            break;

        int pos=msg.find(' ');

        if(pos==-1)
            break;

        string key=msg.substr(0,pos);
        string code=msg.substr(pos+1);

        if(key.size()<2 || code.size()<key.size())
            break;

        cout<<"Generator: "<<key<<endl;
        cout<<"Received code: "<<code<<endl;

        string remainder=crc(code,key);

        cout<<"CRC remainder: "<<remainder<<endl;

        if(remainder==string(key.size()-1,'0')){
            cout<<"No error detected\n";

            cout<<"Original data: "
                <<code.substr(0,code.size()-key.size()+1)<<endl;

            send(client,"A",1,0);
            break;
        }
        else{
            cout<<"Error detected\n";
            cout<<"Requesting retransmission...\n";

            send(client,"N",1,0);
        }
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}