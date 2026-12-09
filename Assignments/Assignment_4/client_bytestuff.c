#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// //if (data[i] == FLAG || data[i] == ESC)
//     stuffedData[j++] = ESC;

// stuffedData[j++] = data[i];


// frame[0] = FLAG;
// strcpy(&frame[1], stuffedData);
// frame[strlen(stuffedData) + 1] = FLAG;
// frame[strlen(stuffedData) + 2] = '\0';


#define FLAG '$'
#define ESC '/'

int main()
{
    int clientSocket;

    char data[1024];
    char stuffedData[2048];
    char frame[2048];

    // Create client socketv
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

    // Take data
    printf("Enter data: ");
    scanf("%s", data);

    // Byte Stuffing
    int j = 0;

    for (int i = 0; data[i] != '\0'; i++)
    {
        // If FLAG or ESC occurs,
        // insert ESC before it
        if (data[i] == FLAG || data[i] == ESC)
        {
            stuffedData[j++] = ESC;
        }

        stuffedData[j++] = data[i];
    }

    stuffedData[j] = '\0';

    // Create frame
    frame[0] = FLAG;

    strcpy(&frame[1], stuffedData);

    frame[strlen(stuffedData) + 1] = FLAG;
    frame[strlen(stuffedData) + 2] = '\0';

    // Display
    printf("\nOriginal Data : %s\n", data);
    printf("Stuffed Data  : %s\n", stuffedData);
    printf("Frame Sent    : %s\n", frame);

    // Send frame
    send(clientSocket,
         frame,
         strlen(frame),
         0);

    // Close socket
    close(clientSocket);

    return 0;
}