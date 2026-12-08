#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sock;
    struct sockaddr_in server;

    char ip[20];
    char result[2000];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Enter IP address: ");
    scanf("%19s", ip);

    /* Send IP to server */
    send(sock, ip, strlen(ip) + 1, 0);

    printf("IP sent successfully.\n");

    /* Receive result from server */
    int n = recv(sock, result, sizeof(result) - 1, 0);

    if (n > 0)
    {
        result[n] = '\0';

        printf("\n========= SERVER RESULT =========\n");
        printf("%s", result);
        printf("=================================\n");
    }

    close(sock);

    return 0;
}