#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>


// for (int i = 8; i < length - 8; i++)
// {
//     data[dataIndex++] = frame[i];
// }

// //char originalData[2048];

// int j = 0;
// int count = 0;

// for (int i = 0; data[i] != '\0'; i++)
// {
//     originalData[j++] = data[i];

//     if (data[i] == '1')
//     {
//         count++;

//         if (count == 5)
//         {
//             i++;
//             count = 0;
//         }
//     }
//     else
//     {
//         count = 0;
//     }
// }
// originalData[j] = '\0';

int main()
{
    int serverSocket, clientSocket;
    char frame[2048];
    char data[2048];

    // Crevate socket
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

    // Receive stuffed frame
    int bytesReceived = recv(clientSocket, frame, sizeof(frame) - 1, 0);

    frame[bytesReceived] = '\0';

    printf("\nReceived Frame: %s\n", frame);

    // Remove starting and ending FLAG
    int length = strlen(frame);

    int dataIndex = 0;

    for (int i = 8; i < length - 8; i++)
    {
        data[dataIndex++] = frame[i];
    }

    data[dataIndex] = '\0';

    // Bit Destuffing
    char originalData[2048];

    int j = 0;
    int count = 0;

    for (int i = 0; data[i] != '\0'; i++)
    {
        originalData[j++] = data[i];

        if (data[i] == '1')
        {
            count++;

            if (count == 5)
            {
                // Skip the stuffed 0
                i++;
                count = 0;
            }
        }
        else
        {
            count = 0;
        }
    }

    originalData[j] = '\0';

    printf("After Bit Destuffing: %s\n", originalData);

    close(clientSocket);
    close(serverSocket);

    return 0;
}
