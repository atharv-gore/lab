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
    bool lost=false;

    char frame[2];

    while(true){
        int bytes=recv(client,frame,2,0);

        if(bytes!=2)break;

        int seq=frame[0]-'0';

        if(seq==expected){
            cout<<"Received Frame "<<seq <<": "<<frame[1]<<endl;
            expected=1-expected;

            if(!lost){  //intensionally 1time packet lost for simulation
                cout<<"Simulating ACK loss\n";
                lost=true;
                continue; //skip ACK
            }
        }
        else{
            cout<<"Duplicate Frame "<<seq <<" discarded\n";
        }

        send(client,&frame[0],1,0);
        cout<<"ACK "<<seq<<" sent\n";
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}