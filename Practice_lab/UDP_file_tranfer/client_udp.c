

// 4. Algorithm
// Client:
// 1. Create UDP socket.
// 2. Configure server IP address and port.
// 3. Open the input file.
// 4. Read file data in chunks.
// 5. Send each chunk using sendto().n
// 6. Send "END" to indicate file completion.
// 7. Close file and socket.
// Server:
// 1. Create UDP socket.
// 2. Bind socket to port 8080.
// 3. Open output file.
// 4. Receive data using recvfrom().
// 5. Write received chunks using fwrite().
// 6. Stop when "END" is received.
// 7. Close file and socket.

// -------------------------------------------------------------------------
// START
// 1. Create UDP socket.
// 2. Set server IP address and port number.
// 3. Open input file in binary read mode.
// 4. IF file cannot be opened:
//       Display "File not found".
//       STOP.
// 5. REPEAT:b
//       Read a chunk of data from the file.

//       IF data is available:
//           Send data to server using sendto().
//    UNTIL end of file is reached.
// 6. Send "END" message to server.

// 7. Close the file.
// 8. Close the socket.
// 9. Display "File sent successfully".
// STOP


// -------------------------------------------------------------------------
// while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
// {
//     sendto(sockfd, buffer, n, 0,
//            (struct sockaddr *)&server, len);
// }

// sendto(sockfd, "END", 3, 0,
//        (struct sockaddr *)&server, len);

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    char buffer[1024];
    FILE *fp;

    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    fp = fopen("input.txt", "rb");

    if (fp == NULL)
    {
        printf("File not found.\n");
        return 1;
    }

    int n;

    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        sendto(sockfd, buffer, n, 0,
               (struct sockaddr *)&server, len);
    }

    sendto(sockfd, "END", 3, 0,
           (struct sockaddr *)&server, len);

    printf("File sent successfully.\n");

    fclose(fp);
    close(sockfd);

    return 0;
}
