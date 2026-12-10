------a---------
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32

.\server.exe

then new terminal
.\client.exe

-------b----------
g++ receiver.cpp -o receiver.exe -lws2_32
g++ sender.cpp -o sender.exe -lws2_32