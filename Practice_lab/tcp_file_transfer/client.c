


// FILE *fp = fopen("input.txt", "rb");
// while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
// {
//     send(sock, buffer, n, 0);
// }
// fclose(fp);
// shutdown(sock, SHUT_WR);

//--------------------------------------------------------------------------------------

//pseudocode
// START
// Create TCP socket
// Set server IP and port
// Connect to server
// Open input file in read-binary mode

// WHILE data is available in file
//     Read data using fread()
//     Send data using send()
// END WHILE
// Close file
// Shutdown sending connection
// Close socket
// STOP

//--------------------------------------------------------------------------------------

// Client Algorithm
// 1. Start.
// 2. Create a TCP socket using socket().
// 3. Configure server IP address and port number.
// 4. Connect to server using connect().
// 5. Open the source file using fopen().
// 6. Read file data using fread().
// 7. Send data to server using send().
// 8. Repeat steps 6–7 until the entire file is sent.
// 9. Close the file.
// 10. Call shutdown() to indicate that no more data will be sent.
// 11. Close the socket.
// 12. Stop.


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

int main()
{
    int sock;
    char buffer[1024];
    int n;

    struct sockaddr_in server_addr;

    // 1. Create TCP socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // 2. Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    printf("Connected to server!\n");

    // 4. Open source file
    FILE *fp = fopen("input.txt", "rb");

    if (fp == NULL)
    {
        perror("File opening failed");
        close(sock);
        return 1;
    }

    // 5. Read and send file data
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        int sent = 0;

        while (sent < n)
        {
            int bytes = send(sock, buffer + sent, n - sent, 0);

            if (bytes <= 0)
            {
                perror("Send failed");
                fclose(fp);
                close(sock);
                return 1;
            }

            sent += bytes;
        }
    }

    // 6. Finish sending
    fclose(fp);

    shutdown(sock, SHUT_WR);

    printf("File sent successfully!\n");

    // 7. Close socket
    close(sock);

    return 0;
}
