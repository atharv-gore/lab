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

    //character to binary
    string data=bitset<8>((unsigned char)ch).to_string();
    if(m==7)
        data=data.substr(1);

    cout<<"ASCII data: "<<data<<endl;

    //2^r >= m+r+1
    // Calculate number of parity bits
    int r=0;
    while((1<<r)<m+r+1)
        r++;

    int n=m+r;
    int h[20]={0};
    int j=0; //traverse original string

    // Insert data bits
    for(int i=1;i<=n;i++){
        if((i&(i-1))!=0){
            h[i]=data[j]-'0';
            j++;
        }
    }

    // Calculate parity bits
    for(int p=1;p<=n;p*=2){
        for(int i=1;i<=n;i++){
            if(i&p)
                h[p]^=h[i];
        }
    }

    cout<<"Hamming code: ";
    for(int i=1;i<=n;i++)
        cout<<h[i];

    // Introduce single-bit error
    int error;
    cout<<"\nEnter error position (0 for no error): ";
    cin>>error;

    if(error>=1 && error<=n) h[error]^=1;

    // Convert array into string
    string code="";
    for(int i=1;i<=n;i++)
        code+=char(h[i]+'0');

    cout<<"Transmitted code: "<<code<<endl;

    // Send complete Hamming code
    int total=0;
    while(total<n){
        int sent=send(s,code.c_str()+total,n-total,0);

        if(sent<=0){
            cout<<"Transmission failed\n";
            closesocket(s);
            WSACleanup();
            return 1;
        }

        total+=sent;
    }

    shutdown(s,SD_SEND);

    closesocket(s);
    WSACleanup();
    return 0;
}

// (1<<r) : Calculates 2 raised to power r.
// (i&(i-1))!=0 : Identifies data positions by skipping 1,2,4,8.
// (i&p) : Start at p, take p bits, skip p bits and repeat.
// h[p]^=h[i] : Calculate even parity using XOR.

// p*=2 : Generate parity positions 1,2,4,8.
// error+=p : Add failed parity positions to find error position.

// char(h[i]+'0') : Convert integer into character.

// value=value*2+(b-'0') : Convert binary into decimal.
