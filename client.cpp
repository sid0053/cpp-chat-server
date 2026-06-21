#include <iostream>
#include <winsock2.h>
#include <thread>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

SOCKET clientSocket;

void receiveMessages() {
    char buffer[1024];
    
    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        
        if (bytesReceived <= 0) {
            cout << "Disconnected from server." << endl;
            break;
        }
        
        buffer[bytesReceived] = '\0';
        cout << "\n" << buffer << "\nYou: ";
        cout.flush();
    }
}

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    string serverIP;
    cout << "Enter server IP (press Enter for localhost): ";
    getline(cin, serverIP);

    if (serverIP.empty()) {
        serverIP = "127.0.0.1";
    }
    

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr(serverIP.c_str()); 
    
    int result = connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    
    if (result == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        return 1;
    }
    
    string username;
    cout << "Enter your username: ";
    getline(cin, username);
    
    cout << "Connected to chat server!" << endl;
    cout << "Type your messages below ('quit' to exit):\n" << endl;
    
    thread receiveThread(receiveMessages);
    receiveThread.detach();
    
    string message;
    while (true) {
        cout << "You: ";
        getline(cin, message);
        
        if (message == "quit") {
            break;
        }
        
        string fullMessage = username + ": " + message;
        send(clientSocket, fullMessage.c_str(), fullMessage.length(), 0);
    }
    
    closesocket(clientSocket);
    WSACleanup();
    return 0;
}