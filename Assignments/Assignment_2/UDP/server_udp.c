
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int serversocket;
    char servermessage[] = "Hello Client and we are connected now";
    char clientmessage[256];

    struct sockaddr_in serveraddress, clientaddress;
    socklen_t len = sizeof(clientaddress);

    // Create UDP socket
    serversocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serversocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    printf("Socket created successfully\n");

    // Set server address
    memset(&serveraddress, 0, sizeof(serveraddress));

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serversocket,
             (struct sockaddr *)&serveraddress,
             sizeof(serveraddress)) < 0)
    {
        perror("Binding failed");
        close(serversocket);
        return 1;
    }

    printf("Binding successful\n");
    printf("Waiting for client...\n");

    // Receive message from client
    int n = recvfrom(serversocket,
                     clientmessage,
                     sizeof(clientmessage) - 1,
                     0,
                     (struct sockaddr *)&clientaddress,
                     &len);

    if (n < 0)
    {
        perror("Receive failed");
        close(serversocket);
        return 1;
    }

    clientmessage[n] = '\0';

    printf("Message from Client: %s\n", clientmessage);

    // Send reply to client
    if (sendto(serversocket,
               servermessage,
               strlen(servermessage) + 1,
               0,
               (struct sockaddr *)&clientaddress,
               len) < 0)
    {
        perror("Send failed");
        close(serversocket);
        return 1;
    }

    printf("Reply sent successfully\n");

    // Close socket
    close(serversocket);

    return 0;
}
