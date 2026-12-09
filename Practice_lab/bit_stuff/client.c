#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// if (data[i] == '1')
// {
//     count++;

//     if (count == 5)
//     {
//         stuffedData[j++] = '0';
//         count = 0;
//     }
// }
// else
// {
//     count = 0;
// }
// strcpy(frame, "01111110");
// strcat(frame, stuffedData);
// strcat(frame, "01111110");
int main()
{
    int clientSocket;

    char data[1024];
    char stuffedData[2048];
    char frame[2048];

    // Create socket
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

    // Connect
    if (connect(clientSocket,
                (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0)
    {
        printf("Connection failed\n");
        return 1;
    }

    printf("Connected to server\n");

    // Take binary data
    printf("Enter binary data: ");
    scanf("%s", data); //111110111111

    // Bit Stuffing
    int j = 0;   // j tells us where to put the next bit in stuffedData.
    int count = 0; // count tells us how many consecutive 1s we have seen in the original data.

    for (int i = 0; data[i] != '\0'; i++)
    {
        stuffedData[j++] = data[i]; 
        // Put the current input bit into the stuffed data.
        // Suppose
        // data[i] = '1'
        // Then:
        // stuffedData[j] = '1'
        // and after that:
        // j++
        // So we always copy the original bit first.

        //similar to 
        // stuffedData[j] = data[i];
        // j++;

        //So suppose initially:
        // j = 0
        // data[i] = '1'

        // Then:
        // stuffedData[j] = data[i];
        // becomes:
        // stuffedData[0] = '1';
        // Then:
        // j++;
        // makes:
        // j = 1

        // So:
        // stuffedData:

        // index     0
        //           ↓
        //         ┌───┐
        //         │ 1 │
        //         └───┘

        
        if (data[i] == '1')
        {
            count++;

            if (count == 5)
            {
                // Insert 0 after five 1s
                stuffedData[j++] = '0';

                count = 0;
            }
        }
        else
        {
            count = 0;
        }
    }

    stuffedData[j] = '\0';

    // Create frame
    strcpy(frame, "01111110");
    strcat(frame, stuffedData);
    strcat(frame, "01111110");
    //frame       = 01111110
    // stuffedData = 1111101111101

    // Display
    printf("\nOriginal Data : %s\n", data);
    printf("Stuffed Data  : %s\n", stuffedData);
    printf("Frame Sent    : %s\n", frame);

    // Send frame
    send(clientSocket, frame, strlen(frame), 0);

    // Close
    close(clientSocket);

    return 0;
}
