

// CLIENT = READ + SEND
// fopen → fread → send → fclose
// SERVER = RECEIVE + WRITE
// fopen → recv → fwrite → fclose


// FILE *fp = fopen("received_file", "wb");
// while ((n = recv(client_fd, buffer, sizeof(buffer), 0)) > 0)
// {
//     fwrite(buffer, 1, n, fp);
// }
// fclose(fp);

// --------------------------------------------------------------------------------------

//PSEUDOCODE
// START
// Create TCP socket
// Set server IP and port
// Bind socket
// Listen for client
// Accept client connection

// Open received_file in write-binary mode
// WHILE data is received
//     Receive data using recv()
//     Write data using fwrite()
// END WHILE
// Close file
// Close client socket
// Close server socket
// STOP

//--------------------------------------------------------------------------------------
// Server Algorithm
// 1. Start.
// 2. Create a TCP socket using socket().
// 3. Configure server IP address and port number.
// 4. Bind socket using bind().
// 5. Listen for client connections using listen().
// 6. Accept client connection using accept().
// 7. Open destination file using fopen().
// 8. Receive data using recv().
// 9. Write received data into the file using fwrite().
// 10. Repeat steps 8–9 until the client finishes sending data.
// 11. Close the file and sockets.
// 12. Stop.


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    char buffer[1024];
    int n;

    struct sockaddr_in server_addr;

    // 1. Create TCP socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // 2. Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }

    // 4. Listen
    listen(server_fd, 5);

    printf("Server waiting for client...\n");

    // 5. Accept client
    client_fd = accept(server_fd, NULL, NULL);

    if (client_fd < 0)
    {
        perror("Accept failed");
        close(server_fd);
        return 1;
    }

    printf("Client connected!\n");

    // 6. Open destination file
    FILE *fp = fopen("received_file", "wb");

    if (fp == NULL)
    {
        perror("File opening failed");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    // 7. Receive file data
    while ((n = recv(client_fd, buffer, sizeof(buffer), 0)) > 0)
    {
        fwrite(buffer, 1, n, fp);
    }

    if (n < 0)
        perror("Receive failed");
    else
        printf("File received successfully!\n");

    // 8. Close file and sockets
    fclose(fp);
    close(client_fd);
    close(server_fd);

    return 0;
}
