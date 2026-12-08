
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9000
#define BUFFER_SIZE 4096

int main()
{
    char buffer[BUFFER_SIZE];
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress;
    FILE *f;

    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    // Initialize server address
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serverSocket,
             (struct sockaddr *)&serverAddress,
             sizeof(serverAddress)) < 0)
    {
        perror("Binding failed");
        close(serverSocket);
        return 1;
    }

    // Listen for clients
    if (listen(serverSocket, 3) < 0)
    {
        perror("Listening failed");
        close(serverSocket);
        return 1;
    }

    printf("Server is listening...\n");

    // Accept client
    clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket < 0)
    {
        perror("Accept failed");
        close(serverSocket);
        return 1;
    }

    printf("Client connected.\n");

    // Open destination file
    f = fopen("copy.txt", "wb");

    if (f == NULL)
    {
        perror("File cannot be opened");
        close(clientSocket);
        close(serverSocket);
        return 1;
    }

    // Receive and write file
    ssize_t n;

    while ((n = recv(clientSocket, buffer,
                     sizeof(buffer), 0)) > 0)
    {
        size_t written = fwrite(buffer, 1, n, f);

        if (written != (size_t)n)
        {
            perror("File write failed");
            fclose(f);
            close(clientSocket);
            close(serverSocket);
            return 1;
        }
    }

    if (n < 0)
    {
        perror("Receive failed");
        fclose(f);
        close(clientSocket);
        close(serverSocket);
        return 1;
    }

    printf("File received successfully.\n");

    fclose(f);
    close(clientSocket);
    close(serverSocket);

    return 0;
}
