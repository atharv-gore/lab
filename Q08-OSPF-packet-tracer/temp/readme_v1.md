Devices:

Routers : Router0, Router1, Router2 (2911)
Switches: Switch0, Switch1, Switch2 (2960-24TT)
PCs : PC0, PC1, PC2 (PC-PT)

Router <-> Router (Copper Cross-Over):

Router0 G0/1 <-> Router1 G0/1
Router0 G0/2 <-> Router2 G0/1
Router1 G0/2 <-> Router2 G0/2

Router <-> Switch (Copper Straight-Through):

Router0 G0/0 <-> Switch0 G0/1
Router1 G0/0 <-> Switch1 G0/1
Router2 G0/0 <-> Switch2 G0/1

Switch <-> PC (Copper Straight-Through):

Switch0 F0/1 <-> PC0 Fa0
Switch1 F0/1 <-> PC1 Fa0
Switch2 F0/1 <-> PC2 Fa0

**PC IP CONFIGURATION (Desktop -> IP Configuration -> Static)**
PC0: IP 192.168.0.10 | Mask 255.255.255.0 | Gateway 192.168.0.1 
PC1: IP 192.168.1.10 | Mask 255.255.255.0 | Gateway 192.168.1.1 
PC2: IP 192.168.2.10 | Mask 255.255.255.0 | Gateway 192.168.2.1

**Router0**
enable
configure terminal
hostname Router0
no ip domain-lookup

interface g0/0
 ip address 192.168.0.1 255.255.255.0
 no shutdown
interface g0/1
 ip address 10.0.0.1 255.255.255.252
 no shutdown
interface g0/2
 ip address 10.0.0.5 255.255.255.252
 no shutdown
interface Loopback0
 ip address 209.165.200.225 255.255.255.252
exit

ip route 0.0.0.0 0.0.0.0 Loopback0

router ospf 10
 router-id 1.1.1.1
 auto-cost reference-bandwidth 1000
 passive-interface g0/0
 network 192.168.0.0 0.0.0.255 area 0
 network 10.0.0.0 0.0.0.3 area 0
 network 10.0.0.4 0.0.0.3 area 0
 default-information originate
end
write memory


**Router01:**
enable
configure terminal
hostname Router1
no ip domain-lookup

interface g0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
interface g0/1
 ip address 10.0.0.2 255.255.255.252
 no shutdown
interface g0/2
 ip address 10.0.0.9 255.255.255.252
 no shutdown
exit

router ospf 10
 router-id 2.2.2.2
 auto-cost reference-bandwidth 1000
 passive-interface g0/0
 network 192.168.1.0 0.0.0.255 area 0
 network 10.0.0.0 0.0.0.3 area 0
 network 10.0.0.8 0.0.0.3 area 0
end
write memory



**Router02**
enable
configure terminal
hostname Router2
no ip domain-lookup

interface g0/0
 ip address 192.168.2.1 255.255.255.0
 no shutdown
interface g0/1
 ip address 10.0.0.6 255.255.255.252
 no shutdown
interface g0/2
 ip address 10.0.0.10 255.255.255.252
 no shutdown
exit

router ospf 10
 router-id 3.3.3.3
 auto-cost reference-bandwidth 1000
 passive-interface g0/0
 network 192.168.2.0 0.0.0.255 area 0
 network 10.0.0.4 0.0.0.3 area 0
 network 10.0.0.8 0.0.0.3 area 0
end
write memory



**4. Run & Verification Commands**

On Router0, Router1, Router2 CLI:
show ip interface brief
show ip ospf neighbor
show ip route ospf
show ip protocols


On PC0 Command Prompt:
ping 192.168.1.10
ping 192.168.2.10
ping 209.165.200.225
tracert 192.168.2.10

Failover test (optional):

! On Router0:
configure terminal
interface g0/1
 shutdown
! On PC0:
tracert 192.168.1.10
! Restore on Router0:
interface g0/1
 no shutdown
end