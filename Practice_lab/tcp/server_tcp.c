
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if(server_sock < 0)
    {
        perror("Socket failed to create");
        return 1;
    }

    printf("Socket created\n");

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if(bind(server_sock, (struct sockaddr*)&server_addr,
            sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_sock);
        return 1;
    }

    // Listen
    if(listen(server_sock, 5) < 0)
    {
        perror("Listen failed");
        close(server_sock);
        return 1;
    }

    printf("Waiting for incoming connections...\n");

    // Accept client
    client_sock = accept(server_sock, NULL, NULL);

    if(client_sock < 0)
    {
        perror("Accept failed");
        close(server_sock);
        return 1;
    }

    printf("Client connected\n");

    // Receive message
    int n = recv(client_sock, buffer, sizeof(buffer)-1, 0);

    if(n > 0)
    {
        buffer[n] = '\0';
        printf("Message received from client: %s\n", buffer);
    }

    // Send reply
    char reply[] = "Hello Client!";
    send(client_sock, reply, strlen(reply), 0);

    printf("Reply sent to client: %s\n", reply);

    // Close sockets
    close(client_sock);
    close(server_sock);

    return 0;
}
