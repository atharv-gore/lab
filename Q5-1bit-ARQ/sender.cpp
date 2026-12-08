#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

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

    int timeout=3000;
    setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,(char*)&timeout,sizeof(timeout));

    int n;
    cout<<"Enter number of frames: ";
    cin>>n;

    int seq=0;
    for(int i=0;i<n;i++){
        char data;

        cout<<"Enter data: ";
        cin>>data;

        char frame[2];

        frame[0]=seq+'0';
        frame[1]=data;

        while(true){
            cout<<"Sending Frame "<<seq<<": "<<data<<endl;
            send(s,frame,2,0);
            
            char ack;
            int bytes=recv(s,&ack,1,0);

        //  1 = One-byte acknowledgement received
        //  0 = Connection closed
        // -1 = Socket error, possibly timeout
            if(bytes==1 && ack==frame[0]){
                cout<<"ACK "<<ack<<" received\n";
                break;
            }
            else if(bytes==SOCKET_ERROR && WSAGetLastError()==WSAETIMEDOUT){
                cout<<"Timeout! Retransmitting frame\n";
            }
            else if(bytes<=0){
                closesocket(s);
                WSACleanup();
                return 1;
            }
        }

        seq=1-seq; //alternate seq number
    }

    cout<<"All frames sent successfully\n";

    closesocket(s);
    WSACleanup();
    return 0;
}