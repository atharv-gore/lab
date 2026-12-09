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
    addr.sin_addr.s_addr=INADDR_ANY;

    bind(s,(sockaddr*)&addr,sizeof(addr));
    listen(s,1);

    cout<<"Waiting for sender...\n";
    SOCKET client=accept(s,NULL,NULL);

    if(client==INVALID_SOCKET){
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char buffer[100];
    string code="";
    int bytes;

    // Receive complete Hamming code
    while((bytes=recv(client,buffer,sizeof(buffer),0))>0){
        code.append(buffer,bytes);
    }

    int n=code.size();

    // Validate received code
    if(bytes<0 || (n!=11 && n!=12) ||
       code.find_first_not_of("01")!=string::npos){

        cout<<"Invalid Hamming code\n";
        closesocket(client);
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout<<"Received code: "<<code<<endl;

    // Convert string into integer array
    int h[20]={0};

    for(int i=1;i<=n;i++)
        h[i]=code[i-1]-'0';

    // Detect error position
    int error=0;

    for(int p=1;p<=n;p*=2){
        int parity=0;

        for(int i=1;i<=n;i++){
            if(i&p)
                parity^=h[i];
        }

        if(parity!=0)
            error+=p;
    }

    // Correct error
    if(error==0){
        cout<<"No error detected\n";
    }
    else if(error<=n){
        cout<<"Error at position: "<<error<<endl;
        h[error]^=1;
    }
    else{
        cout<<"Cannot correct error\n";
        closesocket(client);
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout<<"Corrected code: ";

    for(int i=1;i<=n;i++)
        cout<<h[i];

    // Extract original data bits
    string data="";

    for(int i=1;i<=n;i++){
        if((i&(i-1))!=0)
            data+=char(h[i]+'0');
    }

    cout<<"\nOriginal ASCII: "<<data<<endl;

    // Convert binary into decimal
    int value=0;

    for(char b:data)
        value=value*2+(b-'0');

    cout<<"Original character: "<<char(value)<<endl;

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}