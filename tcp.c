#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define PORT 5000
#define buffer_size 1024
#define SERVER_IP "127.0.0.1"

int main(){
    WSADATA wsaData;
    SOCKET network_socket;
    struct sockaddr_in server_address;
    // Buffers for send/receive
    char client_message[1024];
    int connection_status;
    int bytes_sent;
    //  Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }
    printf(" Winsock initialized successfully\n");
    //  Create socket 
    network_socket = socket(AF_INET,SOCK_STREAM,0);
    if (network_socket == INVALID_SOCKET) {
        printf("socket failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }
    // ===================== 3) Prepare server address =====================
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    // Convert "127.0.0.1" into binary form
        if (inet_pton(AF_INET, SERVER_IP, &server_address.sin_addr) <= 0) {
        printf("inet_pton failed\n");
        closesocket(network_socket);
        WSACleanup();
        return 1;
    }
connection_status = connect(
    network_socket,
    (struct sockaddr *)&server_address,
    sizeof(server_address)
);

if (connection_status == SOCKET_ERROR) {
        printf("connect failed: %d\n", WSAGetLastError());
        closesocket(network_socket);
        WSACleanup();
        return 1;
    }
        printf("Connected to server %s:%d\n", SERVER_IP, PORT);
        
    snprintf(client_message, sizeof(client_message), "Hello from C client\n");
        char server_response[1024]; 
  //  Send message  
     bytes_sent = send(network_socket, client_message, (int)strlen(client_message), 0);
        if (bytes_sent == SOCKET_ERROR) {
        printf("send failed: %d\n", WSAGetLastError());
        closesocket(network_socket);
        WSACleanup();
        return 1;
    }

    printf("Sent: %s", client_message);
     
        int bytes_received = recv(network_socket, server_response, sizeof(server_response) - 1, 0);  
        if (bytes_received == SOCKET_ERROR) {
        printf("recv failed: %d\n", WSAGetLastError());
    }
        else if (bytes_received == 0) {
        printf("⚠️ Server closed the connection\n"); 
        }
        else {
         server_response[bytes_received] = '\0';
        printf("⬅️ Received: %s\n", server_response);
        }

    

closesocket(network_socket);
    WSACleanup();
    printf("✅ Socket closed and Winsock cleaned up\n");

    return 0;

}
