
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9000

int main()
{
    int serversocket, client_socket;
    struct sockaddr_in serveraddress;

    char servermessage[] = "Hello Client and we are connected now";

    // Create TCP socket
    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serversocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    printf("Socket created successfully\n");

    // Configure server address
    memset(&serveraddress, 0, sizeof(serveraddress));

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(PORT);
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

    // Listen for clients
    if (listen(serversocket, 3) < 0)
    {
        perror("Listen failed");
        close(serversocket);
        return 1;
    }

    printf("Waiting for client connection...\n");

    // Accept client connection
    client_socket = accept(serversocket, NULL, NULL);

    if (client_socket < 0)
    {
        perror("Accept failed");
        close(serversocket);
        return 1;
    }

    printf("Connection accepted successfully\n");

    // Send message to client
    size_t total = 0;
    size_t msglen = strlen(servermessage);

    while (total < msglen)
    {
        ssize_t n = send(client_socket,
                         servermessage + total,
                         msglen - total,
                         0);

        if (n <= 0)
        {
            perror("Send failed");
            close(client_socket);
            close(serversocket);
            return 1;
        }

        total += (size_t)n;
    }

    printf("Message sent to client\n");

    // Close sockets
    close(client_socket);
    close(serversocket);

    return 0;
}
