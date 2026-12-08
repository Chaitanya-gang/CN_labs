
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

int main()
{
    int clientsocket;
    char message[] = "Hello Server";
    char serverresponse[256];

    struct sockaddr_in serveraddress;
    socklen_t len = sizeof(serveraddress);

    // Create UDP socket
    clientsocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (clientsocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    printf("Socket created successfully\n");

    // Set server address
    memset(&serveraddress, 0, sizeof(serveraddress));

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Send message to server
    if (sendto(clientsocket,
               message,
               strlen(message) + 1,
               0,
               (struct sockaddr *)&serveraddress,
               sizeof(serveraddress)) < 0)
    {
        perror("Send failed");
        close(clientsocket);
        return 1;
    }

    printf("Message sent to server\n");

    // Receive reply from server
    int n = recvfrom(clientsocket,
                     serverresponse,
                     sizeof(serverresponse) - 1,
                     0,
                     (struct sockaddr *)&serveraddress,
                     &len);

    if (n < 0)
    {
        perror("Receive failed");
        close(clientsocket);
        return 1;
    }

    serverresponse[n] = '\0';

    printf("Reply from Server: %s\n", serverresponse);

    // Close socket
    close(clientsocket);

    return 0;
}
