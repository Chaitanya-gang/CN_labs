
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
    int clientSocket;
    struct sockaddr_in serverAddress;
    FILE *f;

    // Create socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Initialize server address
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(clientSocket,
                (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0)
    {
        perror("Connection failed");
        close(clientSocket);
        return 1;
    }

    printf("Connection established.\n");

    // Open file
    f = fopen("temp.txt", "rb");

    if (f == NULL)
    {
        perror("File cannot be opened");
        close(clientSocket);
        return 1;
    }

    // Read and send file
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), f)) > 0)
    {
        size_t total = 0;

        while (total < n)
        {
            ssize_t sent = send(clientSocket,
                                buffer + total,
                                n - total, 0);

            if (sent <= 0)
            {
                perror("Send failed");
                fclose(f);
                close(clientSocket);
                return 1;
            }

            total += sent;
        }
    }

    if (ferror(f))
    {
        perror("File read failed");
        fclose(f);
        close(clientSocket);
        return 1;
    }

    printf("File sent successfully.\n");

    fclose(f);

    // Signal end of file to server
    shutdown(clientSocket, SHUT_WR);

    close(clientSocket);

    return 0;
}
