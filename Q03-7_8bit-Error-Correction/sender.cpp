#include <iostream>
#include <winsock2.h>
#include <bitset>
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

    char ch;
    int m;

    cout<<"Enter ASCII bits (7 or 8): ";
    cin>>m;

    cout<<"Enter character: ";
    cin>>ch;

    if((m!=7 && m!=8) || (m==7 && (unsigned char)ch>127)){
        cout<<"Invalid input\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    string data=bitset<8>((unsigned char)ch).to_string();

    if(m==7) data=data.substr(1);
    cout<<"ASCII data: "<<data<<endl;

    int r=0;
    while((1<<r)<m+r+1)
        r++;

    int n=m+r;
    int h[20]={0};
    int j=0;

    for(int i=1;i<=n;i++){
        if((i&(i-1))!=0){
            h[i]=data[j]-'0';
            j++;
        }
    }

    for(int p=1;p<=n;p*=2){
        for(int i=1;i<=n;i++){
            if(i&p) h[p]^=h[i]; //xor
        }
    }

    cout<<"Hamming code: ";
    for(int i=1;i<=n;i++)
        cout<<h[i];

    int error;
    cout<<"\nEnter error position (0 for no error): ";
    cin>>error;

    if(error>=1 && error<=n)
        h[error]^=1;

    string code="";
    for(int i=1;i<=n;i++)
        code+=char(h[i]+'0');

    cout<<"Transmitted code: "<<code<<endl;
    send(s,code.c_str(),code.size(),0);

    closesocket(s);
    WSACleanup();
    return 0;
}