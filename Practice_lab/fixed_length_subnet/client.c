
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s;
    struct sockaddr_in server;

    char ip[20], buffer[100], result[2000];
    int prefix, subnets;

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (struct sockaddr*)&server, sizeof(server));

    printf("Enter Network IP: ");
    scanf("%s", ip);

    printf("Enter Prefix: ");
    scanf("%d", &prefix);

    printf("Enter Number of Subnets: ");
    scanf("%d", &subnets);

    sprintf(buffer, "%s %d %d", ip, prefix, subnets);

    send(s, buffer, strlen(buffer) + 1, 0);

    recv(s, result, sizeof(result), 0);

    printf("\n--- SUBNETTING RESULT ---\n");
    printf("%s\n", result);

    close(s);

    return 0;
}
