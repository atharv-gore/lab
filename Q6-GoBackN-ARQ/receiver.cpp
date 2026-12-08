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

    int expected=0;
    char frame;

    while(recv(client,&frame,1,0)==1){
        int seq=frame-'0';

        if(seq==expected){
            cout<<"Received Frame "<<seq<<endl;
            expected++;
        }
        else{
            cout<<"Frame "<<seq<<" discarded\n";
        }

        char ack=expected-1+'0';
        send(client,&ack,1,0);

        cout<<"ACK "<<expected-1<<" sent\n";
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}