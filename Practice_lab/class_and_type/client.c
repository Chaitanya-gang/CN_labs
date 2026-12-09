
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sock;
    struct sockaddr_in server;

    char ip[100];
    char result[300];

    // Create TCP socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // Server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    // Input IP address
    printf("Enter IP address: ");
    scanf("%99s", ip);

    // Send IP to server
    send(sock, ip, strlen(ip), 0);

    // Receive result
    int n = recv(sock, result, sizeof(result) - 1, 0);

    if (n > 0)
    {
        result[n] = '\0';
        printf("\n--- IP DETAILS ---\n");
        printf("%s\n", result);
    }

    close(sock);

    return 0;
}
