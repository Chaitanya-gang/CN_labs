#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>


//
// CLIENT
// count = strlen(data) + 1;
// send(clientSocket, &count, sizeof(count), 0);
// send(clientSocket, data, strlen(data), 0);

// // SERVER
// recv(clientSocket, &count, sizeof(count), 0);
// dataLength = count - 1;
// recv(clientSocket, buffer, dataLength, 0);
// buffer[dataLength] = '\0';
int main()
{
    int clientSocket;
    char data[1024];

    // Create client socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0)
    {
        printf("Socket creation failed\n");
        return 1;
    }

    printf("Client socket created\n");

    // Server address
    struct sockaddr_in serverAddress;

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(clientSocket,
                (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0)
    {
        printf("Connection failed\n");
        return 1;
    }

    printf("Connected to server\n");

    // Take data from user
    printf("Enter data: ");
    scanf("%s", data);

    // Calculate byte count
    int dataLength = strlen(data);

    // Count includes the count byte itself
    int count = dataLength + 1;

    // Send count
    send(clientSocket, &count, sizeof(count), 0);

    // Send actual data
    send(clientSocket, data, dataLength, 0);

    printf("\nFrame sent:\n");
    printf("[%d][%s]\n", count, data);

    // Close socket
    close(clientSocket);

    return 0;
}