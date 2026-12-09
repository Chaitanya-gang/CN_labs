#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define FLAG '$'
#define ESC '/'

// for (int i = 1; i < length - 1; i++)
//     data[j++] = frame[i];

// if (data[i] == ESC)
// {
//     i++;
//     originalData[j++] = data[i];
// }
// else
// {
//     originalData[j++] = data[i];
// }


// Expected output:
// Client
// Original Data : A$B/C
// Stuffed Data  : A/$B//C
// Frame Sent    : $A/$B//C$




// Server
// Received Frame:
// $A/$B//C$

// After Removing Flags:
// A/$B//C

// After Byte Destuffing:
// A$B/C
int main()
{
    int serverSocket, clientSocket;
    char frame[2048];
    char data[2048];
    char originalData[2048];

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

    // Bind
    if (bind(serverSocket,
             (struct sockaddr *)&serverAddress,
             sizeof(serverAddress)) < 0)
    {
        printf("Bind failed\n");
        return 1;
    }

    printf("Bind successful\n");

    // Listen
    listen(serverSocket, 5);

    printf("Server waiting for client...\n");

    // Accept client
    clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket < 0)
    {
        printf("Accept failed\n");
        return 1;
    }

    printf("Client connected\n");

    // Receive frame
    int bytesReceived = recv(clientSocket,
                             frame,
                             sizeof(frame) - 1,
                             0);

    frame[bytesReceived] = '\0';

    printf("\nReceived Frame: %s\n", frame);

    // Remove starting and ending FLAG
    int length = strlen(frame);

    int j = 0;

    for (int i = 1; i < length - 1; i++)
    {
        data[j++] = frame[i];
    }

    data[j] = '\0';

    printf("After Removing Flags: %s\n", data);

    // Byte Destuffing
    j = 0;

    for (int i = 0; data[i] != '\0'; i++)
    {
        if (data[i] == ESC)
        {
            // Skip ESC and take next character
            i++;
            originalData[j++] = data[i];
        }
        else
        {
            originalData[j++] = data[i];
        }
    }

    originalData[j] = '\0';

    printf("After Byte Destuffing: %s\n", originalData);

    // Close sockets
    close(clientSocket);
    close(serverSocket);

    return 0;
}