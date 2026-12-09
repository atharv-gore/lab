Q13 - UDP FILE TRANSFER

1. Open PowerShell in the Q13 folder.

cd "D:\TY\CN\LAB\Q13-UDP-Berkslay-socket"

2. Compile both programs.

g++ sender.cpp -o sender.exe -lws2_32
g++ receiver.cpp -o receiver.exe -lws2_32

3. Open Wireshark, select Adapter for loopback traffic capture and start capture.
Apply display filter:
udp.port == 5000

4. Open two terminals in the same folder.
Start receiver first. Enter the filename and wait for "Waiting for file...".
Then run sender in Terminal 2 and enter the original filename.
Wait for both programs to finish before starting the next transfer.

SCRIPT TRANSFER
Terminal 1:
.\receiver.exe
Enter name: received.py
Terminal 2:
.\sender.exe
Enter name: script.py

TEXT TRANSFER
Terminal 1:
.\receiver.exe
Enter name: received.txt
Terminal 2:
.\sender.exe
Enter name: input.txt

AUDIO TRANSFER
Terminal 1:
.\receiver.exe
Enter name: received.mp3
Terminal 2:
.\sender.exe
Enter name: audio.mp3

VIDEO TRANSFER
Terminal 1:
.\receiver.exe
Enter name: received.mp4
Terminal 2:
.\sender.exe
Enter name: video.mp4

5. Verify all files in PowerShell.

fc.exe /b script.py received.py
fc.exe /b input.txt received.txt
fc.exe /b audio.mp3 received.mp3
fc.exe /b video.mp4 received.mp4

Expected: FC: no differences encountered

6. Stop Wireshark capture and save as udp-file-transfer.pcapng.
Right-click a UDP packet > Follow > UDP Stream.

udp.port == 5000
udp.port == 5000 && udp.length > 8
udp.port == 5000 && udp.length == 8 

7. For two-machine execution:
Connect both machines to the same LAN or Wi-Fi.
Run ipconfig on the receiver machine.
Replace 127.0.0.1 in sender.cpp with the receiver's IPv4 address.
Recompile sender.cpp and run receiver first on the other machine.
Allow UDP port 5000 on the receiver's firewall if needed.
Select the Ethernet or Wi-Fi adapter in Wireshark instead of loopback.
