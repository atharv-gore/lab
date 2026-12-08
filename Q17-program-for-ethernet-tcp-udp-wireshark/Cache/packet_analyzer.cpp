// Experiment 17: Analyse Ethernet, IP, TCP and UDP packet formats
// captured through Wireshark (wired network).
//
// Compile:  g++ -std=c++11 packet_analyzer.cpp -o packet_analyzer
// Run:      ./packet_analyzer sample.pcap
//           ./packet_analyzer capture.pcap --summary
//           ./packet_analyzer capture.pcap --filter tcp     (tcp/udp/icmp/arp)
//           ./packet_analyzer capture.pcap --count 5
// Windows:  packet_analyzer.exe capture.pcap

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
using namespace std;

typedef vector<uint8_t> Bytes;

// ---------- Helpers to read numbers from raw bytes ----------
// Network byte order = big-endian, so we build the number byte by byte.
uint16_t be16(const uint8_t *p) { return (p[0] << 8) | p[1]; }
uint32_t be32(const uint8_t *p) { return ((uint32_t)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }
uint16_t rd16(const uint8_t *p, bool little) { return little ? (p[1] << 8) | p[0] : be16(p); }
uint32_t rd32(const uint8_t *p, bool little)
{
    return little ? ((uint32_t)p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0] : be32(p);
}

string macStr(const uint8_t *p)
{
    char b[20];
    snprintf(b, sizeof b, "%02x:%02x:%02x:%02x:%02x:%02x", p[0], p[1], p[2], p[3], p[4], p[5]);
    return b;
}
string ipv4Str(const uint8_t *p)
{
    char b[20];
    snprintf(b, sizeof b, "%d.%d.%d.%d", p[0], p[1], p[2], p[3]);
    return b;
}
string ipv6Str(const uint8_t *p)
{
    char b[50];
    snprintf(b, sizeof b, "%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x",
             p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11], p[12], p[13], p[14], p[15]);
    return b;
}
string hex(unsigned v, int w)
{
    char b[16];
    snprintf(b, sizeof b, "0x%0*x", w, v);
    return b;
}

// ---------- Structures that hold decoded headers ----------
struct Packet
{
    double ts;
    Bytes data;
};

struct Decoded
{
    int len = 0;
    bool hasEth = false, hasIP = false;
    string dstMac, srcMac;
    unsigned etherType = 0;
    int ipVer = 0, ihl = 0, tos = 0, totalLen = 0, id = 0, flags = 0, frag = 0, ttl = 0, proto = 0;
    unsigned ipCsum = 0;
    string srcIP, dstIP;
    int trafficClass = 0;
    unsigned flowLabel = 0;
    int payloadLen6 = 0;
    string l4 = ""; // "TCP", "UDP", "ICMP", "ARP" or ""
    int sport = 0, dport = 0;
    uint32_t seq = 0, ack = 0;
    int tcpHlen = 0, window = 0, urgent = 0, udpLen = 0, icmpType = 0, icmpCode = 0;
    unsigned l4Csum = 0;
    string tcpFlags;
    Bytes payload;
};

// ---------- Read capture file (pcap and pcapng) ----------
bool readCapture(const string &path, vector<Packet> &out, uint32_t &linktype)
{
    ifstream f(path, ios::binary);
    if (!f)
        return false;
    Bytes d((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    if (d.size() < 24)
        return false;
    linktype = 1;

    // ---- classic pcap ----
    if ((d[0] == 0xd4 && d[1] == 0xc3) || (d[0] == 0xa1 && d[1] == 0xb2))
    {
        bool little = (d[0] == 0xd4);
        linktype = rd32(&d[20], little);
        size_t pos = 24;
        while (pos + 16 <= d.size())
        {
            uint32_t s = rd32(&d[pos], little), us = rd32(&d[pos + 4], little);
            uint32_t incl = rd32(&d[pos + 8], little);
            pos += 16;
            if (pos + incl > d.size())
                break;
            Packet p;
            p.ts = s + us / 1e6;
            p.data.assign(d.begin() + pos, d.begin() + pos + incl);
            out.push_back(p);
            pos += incl;
        }
        return true;
    }
    // ---- pcapng ----
    if (d[0] == 0x0a && d[1] == 0x0d && d[2] == 0x0d && d[3] == 0x0a)
    {
        bool little = true;
        size_t pos = 0;
        while (pos + 12 <= d.size())
        {
            uint32_t type = rd32(&d[pos], true);
            if (type == 0x0A0D0D0A)
                little = (d[pos + 8] == 0x4d); // byte-order magic
            type = rd32(&d[pos], little);
            uint32_t blen = rd32(&d[pos + 4], little);
            if (blen < 12 || pos + blen > d.size())
                break;
            const uint8_t *body = &d[pos + 8];
            if (type == 1)
            { // Interface Description Block
                linktype = rd16(body, little);
            }
            else if (type == 6)
            { // Enhanced Packet Block
                uint32_t hi = rd32(body + 4, little), lo = rd32(body + 8, little);
                uint32_t cap = rd32(body + 12, little);
                Packet p;
                p.ts = (((uint64_t)hi << 32) | lo) / 1e6;
                p.data.assign(body + 20, body + 20 + cap);
                out.push_back(p);
            }
            pos += blen;
        }
        return true;
    }
    return false;
}

// ---------- Decode one packet layer by layer ----------
Decoded analyse(const Bytes &pkt)
{
    Decoded r;
    r.len = pkt.size();
    if (pkt.size() < 14)
        return r;

    // Ethernet II (14 bytes)
    const uint8_t *p = &pkt[0];
    r.hasEth = true;
    r.dstMac = macStr(p);
    r.srcMac = macStr(p + 6);
    r.etherType = be16(p + 12);
    size_t off = 14;
    if (r.etherType == 0x8100 && pkt.size() >= 18)
    {
        r.etherType = be16(p + 16);
        off = 18;
    } // VLAN tag

    size_t remain = pkt.size() - off;
    const uint8_t *q = p + off;
    int nextProto = -1;

    if (r.etherType == 0x0800 && remain >= 20)
    { // IPv4
        r.hasIP = true;
        r.ipVer = q[0] >> 4;
        r.ihl = (q[0] & 0x0F) * 4;
        r.tos = q[1];
        r.totalLen = be16(q + 2);
        r.id = be16(q + 4);
        r.flags = be16(q + 6) >> 13;
        r.frag = be16(q + 6) & 0x1FFF;
        r.ttl = q[8];
        r.proto = q[9];
        r.ipCsum = be16(q + 10);
        r.srcIP = ipv4Str(q + 12);
        r.dstIP = ipv4Str(q + 16);
        nextProto = r.proto;
        if (r.ihl < 20 || (size_t)r.ihl > remain)
            return r;
        q += r.ihl;
        remain -= r.ihl;
    }
    else if (r.etherType == 0x86DD && remain >= 40)
    { // IPv6
        r.hasIP = true;
        r.ipVer = 6;
        uint32_t w = be32(q);
        r.trafficClass = (w >> 20) & 0xFF;
        r.flowLabel = w & 0xFFFFF;
        r.payloadLen6 = be16(q + 4);
        r.proto = q[6];
        r.ttl = q[7]; // ttl = hop limit
        r.srcIP = ipv6Str(q + 8);
        r.dstIP = ipv6Str(q + 24);
        nextProto = r.proto;
        q += 40;
        remain -= 40;
    }
    else if (r.etherType == 0x0806)
    { // ARP
        r.l4 = "ARP";
        return r;
    }

    if (nextProto == 6 && remain >= 20)
    { // TCP
        r.l4 = "TCP";
        r.sport = be16(q);
        r.dport = be16(q + 2);
        r.seq = be32(q + 4);
        r.ack = be32(q + 8);
        unsigned of = be16(q + 12);
        r.tcpHlen = (of >> 12) * 4;
        unsigned f = of & 0x1FF;
        const char *names[] = {"FIN", "SYN", "RST", "PSH", "ACK", "URG", "ECE", "CWR", "NS"};
        for (int i = 0; i < 9; i++)
            if (f & (1 << i))
            {
                if (!r.tcpFlags.empty())
                    r.tcpFlags += ",";
                r.tcpFlags += names[i];
            }
        r.window = be16(q + 14);
        r.l4Csum = be16(q + 16);
        r.urgent = be16(q + 18);
        if (r.tcpHlen >= 20 && (size_t)r.tcpHlen <= remain)
            r.payload.assign(q + r.tcpHlen, q + remain);
    }
    else if (nextProto == 17 && remain >= 8)
    { // UDP
        r.l4 = "UDP";
        r.sport = be16(q);
        r.dport = be16(q + 2);
        r.udpLen = be16(q + 4);
        r.l4Csum = be16(q + 6);
        r.payload.assign(q + 8, q + remain);
    }
    else if ((nextProto == 1 || nextProto == 58) && remain >= 4)
    { // ICMP / ICMPv6
        r.l4 = "ICMP";
        r.icmpType = q[0];
        r.icmpCode = q[1];
        r.l4Csum = be16(q + 2);
        r.payload.assign(q + 4, q + remain);
    }
    return r;
}

// ---------- Printing ----------
string etherName(unsigned t)
{
    if (t == 0x0800)
        return "IPv4";
    if (t == 0x0806)
        return "ARP";
    if (t == 0x86DD)
        return "IPv6";
    return "Other";
}
string protoName(int p)
{
    if (p == 1)
        return "ICMP";
    if (p == 6)
        return "TCP";
    if (p == 17)
        return "UDP";
    if (p == 58)
        return "ICMPv6";
    return "Other";
}

void printFull(int n, double ts, const Decoded &r)
{
    printf("======================================================================\n");
    printf("Packet #%d   time=%.6f   length=%d bytes\n", n, ts, r.len);
    if (r.hasEth)
    {
        printf("--- Ethernet II ---\n");
        printf("  Destination MAC : %s\n", r.dstMac.c_str());
        printf("  Source MAC      : %s\n", r.srcMac.c_str());
        printf("  EtherType       : %s (%s)\n", hex(r.etherType, 4).c_str(), etherName(r.etherType).c_str());
    }
    if (r.hasIP)
    {
        printf("--- IPv%d ---\n", r.ipVer);
        if (r.ipVer == 4)
        {
            printf("  Header length   : %d bytes\n", r.ihl);
            printf("  Type of service : %d\n", r.tos);
            printf("  Total length    : %d\n", r.totalLen);
            printf("  Identification  : %d\n", r.id);
            printf("  Flags           : %d%d%d   Fragment offset: %d\n", (r.flags >> 2) & 1, (r.flags >> 1) & 1, r.flags & 1, r.frag);
            printf("  TTL             : %d\n", r.ttl);
            printf("  Checksum        : %s\n", hex(r.ipCsum, 4).c_str());
        }
        else
        {
            printf("  Traffic class   : %d   Flow label: %u\n", r.trafficClass, r.flowLabel);
            printf("  Payload length  : %d\n", r.payloadLen6);
            printf("  Hop limit       : %d\n", r.ttl);
        }
        printf("  Protocol        : %d (%s)\n", r.proto, protoName(r.proto).c_str());
        printf("  Source IP       : %s\n", r.srcIP.c_str());
        printf("  Destination IP  : %s\n", r.dstIP.c_str());
    }
    if (r.l4 == "TCP")
    {
        printf("--- TCP ---\n");
        printf("  Source port     : %d\n", r.sport);
        printf("  Destination port: %d\n", r.dport);
        printf("  Sequence number : %u\n", r.seq);
        printf("  Ack number      : %u\n", r.ack);
        printf("  Header length   : %d bytes\n", r.tcpHlen);
        printf("  Flags           : %s\n", r.tcpFlags.empty() ? "none" : r.tcpFlags.c_str());
        printf("  Window size     : %d\n", r.window);
        printf("  Checksum        : %s\n", hex(r.l4Csum, 4).c_str());
        printf("  Urgent pointer  : %d\n", r.urgent);
    }
    else if (r.l4 == "UDP")
    {
        printf("--- UDP ---\n");
        printf("  Source port     : %d\n", r.sport);
        printf("  Destination port: %d\n", r.dport);
        printf("  Length          : %d\n", r.udpLen);
        printf("  Checksum        : %s\n", hex(r.l4Csum, 4).c_str());
    }
    else if (r.l4 == "ICMP")
    {
        printf("--- ICMP ---\n");
        printf("  Type: %d  Code: %d  Checksum: %s\n", r.icmpType, r.icmpCode, hex(r.l4Csum, 4).c_str());
    }
    else if (r.l4 == "ARP")
    {
        printf("--- ARP --- (not decoded further)\n");
    }
    if (!r.payload.empty())
    {
        printf("--- Payload (%d bytes) ---\n  ", (int)r.payload.size());
        for (size_t i = 0; i < r.payload.size() && i < 32; i++)
            printf("%02x ", r.payload[i]);
        printf("\n");
    }
}

void printRow(int n, const Decoded &r)
{
    string info;
    if (r.l4 == "TCP" || r.l4 == "UDP")
    {
        info = to_string(r.sport) + " -> " + to_string(r.dport);
        if (r.l4 == "TCP")
            info += " [" + r.tcpFlags + "]";
    }
    printf("%-5d%-6s%-18s%-18s%-7d%s\n", n, r.l4.empty() ? "-" : r.l4.c_str(),
           r.srcIP.empty() ? "-" : r.srcIP.c_str(), r.dstIP.empty() ? "-" : r.dstIP.c_str(), r.len, info.c_str());
}

// ---------- Main ----------
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s file.pcap [--summary] [--filter tcp|udp|icmp|arp] [--count N]\n", argv[0]);
        return 1;
    }
    string file = argv[1], filter = "";
    bool summary = false;
    int maxCount = 0;
    for (int i = 2; i < argc; i++)
    {
        string a = argv[i];
        if (a == "--summary")
            summary = true;
        else if (a == "--filter" && i + 1 < argc)
            filter = argv[++i];
        else if (a == "--count" && i + 1 < argc)
            maxCount = atoi(argv[++i]);
    }

    vector<Packet> packets;
    uint32_t linktype = 1;
    if (!readCapture(file, packets, linktype))
    {
        printf("Cannot read file (use .pcap or .pcapng)\n");
        return 1;
    }
    if (linktype != 1)
    {
        printf("Only Ethernet (wired) captures are supported.\n");
        return 1;
    }

    map<string, int> counts;
    int shown = 0;
    if (summary)
        printf("%-5s%-6s%-18s%-18s%-7s%s\n", "No", "Proto", "Source", "Destination", "Len", "Info");
    for (size_t i = 0; i < packets.size(); i++)
    {
        Decoded r = analyse(packets[i].data);
        string name = r.l4.empty() ? "OTHER" : r.l4;
        counts[name]++;
        if (!filter.empty())
        {
            string lf = name;
            for (auto &c : lf)
                c = tolower(c);
            if (lf != filter)
                continue;
        }
        if (maxCount && shown >= maxCount)
            continue;
        shown++;
        if (summary)
            printRow(i + 1, r);
        else
            printFull(i + 1, packets[i].ts, r);
    }
    printf("\n======================================================================\n");
    printf("Total packets in file: %d\nProtocol counts:", (int)packets.size());
    for (auto &kv : counts)
        printf(" %s=%d", kv.first.c_str(), kv.second);
    printf("\n");
    return 0;
}
