#include <iostream>
#include <fstream>
#include <cstdint>
#include <iomanip>
using namespace std;

int get16(unsigned char *p){
    return p[0]*256+p[1];
}

uint32_t get32(unsigned char *p){
    uint32_t ans=0;
    for(int i=0;i<4;i++){
        ans=ans*256+p[i];
    }
    return ans;
}

void printAddress(unsigned char *p,int n,char sep){
    for(int i=0;i<n;i++){
        if(sep==':')
            cout<<hex<<setw(2)<<setfill('0');

        cout<<(int)p[i];

        if(i!=n-1)
            cout<<sep;
    }
    cout<<dec<<endl;
}

int main(){
    ifstream file("capture.pcap",ios::binary);

    if(!file){
        cout<<"File not found";
        return 1;
    }

    unsigned char data[65536];
    uint32_t header[4];
    int count=0;

    file.seekg(24);

    while(file.read((char*)header,16)){
        uint32_t len=header[2];

        if(len>sizeof(data))break;
        if(!file.read((char*)data,len))break;
        if(len<14)continue;

        cout<<"\n===== Packet "<<++count<<" =====\n";

        // 1. Ethernet Header
        cout<<"\nEthernet Header\n";

        cout<<"Destination MAC: ";
        printAddress(data,6,':');

        cout<<"Source MAC: ";
        printAddress(data+6,6,':');

        int type=get16(data+12);
        cout<<"EtherType: "<<hex<<type<<dec<<endl;

        if(type!=0x0800 || len<34)continue;

        // 2. IP Header
        unsigned char *ip=data+14;

        int ihl=(ip[0]&15)*4;
        int protocol=ip[9];

        if(ihl<20 || len<14+ihl)continue;

        cout<<"\nIP Header\n";

        cout<<"Version: "<<(ip[0]>>4)<<endl;
        cout<<"Header Length: "<<ihl<<endl;
        cout<<"Total Length: "<<get16(ip+2)<<endl;
        cout<<"TTL: "<<(int)ip[8]<<endl;
        cout<<"Protocol: "<<protocol<<endl;
        cout<<"Checksum: "<<get16(ip+10)<<endl;

        cout<<"Source IP: ";
        printAddress(ip+12,4,'.');

        cout<<"Destination IP: ";
        printAddress(ip+16,4,'.');

        if(get16(ip+6)&8191)continue;

        unsigned char *p=ip+ihl;

        // 3. TCP Header
        if(protocol==6 && len>=14+ihl+20){
            cout<<"\nTCP Header\n";

            cout<<"Source Port: "<<get16(p)<<endl;
            cout<<"Destination Port: "<<get16(p+2)<<endl;
            cout<<"Sequence: "<<get32(p+4)<<endl;
            cout<<"Acknowledgment: "<<get32(p+8)<<endl;
            cout<<"Header Length: "<<(p[12]>>4)*4<<endl;
            cout<<"Flags: "<<(int)p[13]<<endl;
            cout<<"Window: "<<get16(p+14)<<endl;
            cout<<"Checksum: "<<get16(p+16)<<endl;
        }

        // 4. UDP Header
        else if(protocol==17 && len>=14+ihl+8){
            cout<<"\nUDP Header\n";

            cout<<"Source Port: "<<get16(p)<<endl;
            cout<<"Destination Port: "<<get16(p+2)<<endl;
            cout<<"Length: "<<get16(p+4)<<endl;
            cout<<"Checksum: "<<get16(p+6)<<endl;
        }
    }

    file.close();
    return 0;
}