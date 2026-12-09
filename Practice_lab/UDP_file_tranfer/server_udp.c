// START
// 1. Create UDP socket.
// 2. Set server IP address and port number.
// 3. Bind socket to the specified port.
// 4. Open received.txt in binary write mode.v
// 5. REPEAT:
//       Receive data from client using recvfrom().

//       IF received data is "END":
//           BREAK.

//       Write received data into the file using fwrite().

//    UNTIL "END" message is received.

// 6. Close the file.
// 7. Close the socket.
// 8. Display "File received successfully".
// STOP

// while (1)
// {
//     n = recvfrom(sockfd, buffer, sizeof(buffer), 0,
//                  (struct sockaddr *)&client, &len);

//     if (n == 3 && strncmp(buffer, "END", 3) == 0)
//         break;

//     fwrite(buffer, 1, n, fp);
// }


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

    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server, sizeof(server));

    fp = fopen("received.txt", "wb");

    while (1)
    {
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                         (struct sockaddr *)&client, &len);

        if (n <= 0)
            break;

        if (n == 3 && strncmp(buffer, "END", 3) == 0)
            break;

        fwrite(buffer, 1, n, fp);
    }

    printf("File received successfully.\n");

    fclose(fp);
    close(sockfd);

    return 0;
}
