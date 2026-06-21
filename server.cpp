#include <iostream>
#include <winsock2.h>
#include <thread>
#include <mutex>
#include <vector>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

mutex clientsMutex;
vector<SOCKET> clients;   // Saare connected clients ki list

void handleClient(SOCKET clientSocket) {
    char buffer[1024];
    
    while (true) {
        memset(buffer, 0, sizeof(buffer));   // Buffer clear karo
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        
        if (bytesReceived <= 0) {
            // Client disconnect ho gaya
            cout << "A client disconnected." << endl;
            
            clientsMutex.lock();
            // Client ko list se hatao
            for (auto it = clients.begin(); it != clients.end(); ++it) {
                if (*it == clientSocket) {
                    clients.erase(it);
                    break;
                }
            }
            clientsMutex.unlock();
            
            closesocket(clientSocket);
            break;
        }
        
        buffer[bytesReceived] = '\0';
        cout << "Received: " << buffer << endl;
        
        // Message ko SABKO bhejo (broadcast)
        clientsMutex.lock();
        for (SOCKET client : clients) {
            send(client, buffer, bytesReceived, 0);
        }
        clientsMutex.unlock();
    }
}

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);
    
    cout << "Server is listening on port 8080..." << endl;
    
    while (true) {
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);
        cout << "New client connected!" << endl;
        
        clientsMutex.lock();
        clients.push_back(clientSocket);
        clientsMutex.unlock();
        
        // Naya thread banao is client ke liye
        thread clientThread(handleClient, clientSocket);
        clientThread.detach();   // Thread ko independently chalne do
    }
    
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}