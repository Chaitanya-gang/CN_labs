
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 9000

int main()
{
    int clientsocket;
    struct sockaddr_in serveraddress;
    char serverresponse[256];

    // Create TCP socket
    clientsocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientsocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    printf("Socket created successfully\n");

    // Configure server address
    memset(&serveraddress, 0, sizeof(serveraddress));

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(PORT);
    serveraddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Connect to server
    if (connect(clientsocket,
                (struct sockaddr *)&serveraddress,
                sizeof(serveraddress)) < 0)
    {
        perror("Connection failed");
        close(clientsocket);
        return 1;
    }

    printf("Connection established successfully\n");

    // Receive message from server
    size_t total = 0;
    size_t capacity = sizeof(serverresponse) - 1;

    while (total < capacity)
    {
        ssize_t n = recv(clientsocket,
                         serverresponse + total,
                         capacity - total,
                         0);

        if (n < 0)
        {
            perror("Receive failed");
            close(clientsocket);
            return 1;
        }

        if (n == 0)
            break;

        total += (size_t)n;
    }

    serverresponse[total] = '\0';

    printf("Reply from server: %s\n", serverresponse);

    // Close socket
    close(clientsocket);

    return 0;
}
