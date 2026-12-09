#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>


// Expected output:
// Client
// Client socket created
// Connected to server
// Enter data: HELLO
// Frame sent:
// [6][HELLO]

// Server
// Server socket created
// Socket bind successfulg
// Server waiting for client...
// Client connected
// Byte Count = 6
// Received Data = HELLO

int main()
{
    int serverSocket, clientSocket;
    int count;
    char buffer[1024];

    // Create server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0)
    {
        printf("Socket creation failed\n");
        return 1;
    }

    printf("Server socket created\n");

    // Server address
    struct sockaddr_in serverAddress;

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to IP and port
    if (bind(serverSocket,
             (struct sockaddr *)&serverAddress,
             sizeof(serverAddress)) < 0)
    {
        printf("Bind failed\n");
        return 1;
    }

    printf("Socket bind successful\n");

    // Listen for client
    listen(serverSocket, 5);

    printf("Server waiting for client...\n");

    // Accept client connection
    clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket < 0)
    {
        printf("Accept failed\n");
        return 1;
    }

    printf("Client connected\n");

    // Receive byte count
    recv(clientSocket, &count, sizeof(count), 0);

    printf("Byte Count = %d\n", count);

    // Number of actual data bytes
    int dataLength = count - 1;

    // Receive data
    recv(clientSocket, buffer, dataLength, 0);

    buffer[dataLength] = '\0';

    printf("Received Data = %s\n", buffer);

    // Close sockets
    close(clientSocket);
    close(serverSocket);

    return 0;
}