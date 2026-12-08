#include <iostream>
#include <winsock2.h>
using namespace std;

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

    int base=0;
    int window=3;

    bool received[10]={false};
    char frame;

    while(recv(client,&frame,1,0)==1){
        int seq=frame-'0';

        if(seq>=base && seq<base+window && seq<8){
            if(!received[seq]){
                received[seq]=true;
                cout<<"Received Frame "<<seq<<endl;
            }

            send(client,&frame,1,0);
            cout<<"ACK "<<seq<<" sent\n";

            while(base<8 && received[base]){
                cout<<"Delivered Frame "<<base<<endl;
                base++;
            }
        }
        else if(seq>=0 && seq<base){
            cout<<"Duplicate Frame "<<seq<<endl;
            send(client,&frame,1,0); //reject frame, resend ACK 
        }
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}