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

    int n;
    cout<<"Enter number of frames (2-8): ";
    cin>>n;

    if(n<2 || n>8){
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int window=3;
    int base=0,next=0;

    bool acked[10]={false};
    bool lost=false;

    while(base<n){
        while(next<base+window && next<n){
            // Send new frames
            
            char frame=next+'0';
            if(next==1 && !lost){
                cout<<"Frame 1 lost\n";
                lost=true;
            }
            else{
                send(s,&frame,1,0);
                cout<<"Sent Frame "<<next<<endl;
            }

            next++;
        }

        //configure timeout
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(s,&fds);
        timeval t={3,0};

        int ready=select(0,&fds,NULL,NULL,&t);
        if(ready==0){
            // Retransmit unacknowledged frames
            for(int i=base;i<next;i++){
                if(!acked[i]){
                    char frame=i+'0';

                    send(s,&frame,1,0);
                    cout<<"Retransmitting Frame "<<i<<endl;
                }
            }
        }
        else if(ready>0){
            // Receive ACK
            char ack;
            if(recv(s,&ack,1,0) != 1) break;
            
            // Mark acked[a]=true
            int a=ack-'0';
            if(a>=base && a<next){
                acked[a]=true;
                cout<<"ACK "<<a<<" received\n";
            }
            
            // Slide window
            while(base<n && acked[base]) base++;
        }
        else{   //handle socket error and close connection
            break;
        }
    }

    if(base==n)
        cout<<"All frames sent successfully\n";

    closesocket(s);
    WSACleanup();
    return 0;
}