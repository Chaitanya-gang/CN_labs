
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int serverSock, clientSock;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    char ip[100];
    char result[300];

    serverSock = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSock < 0)
    {
        perror("Socket failed");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSock, (struct sockaddr *)&server, sizeof(server));

    listen(serverSock, 5);

    printf("Server waiting for client...\n");

    clientSock = accept(serverSock, (struct sockaddr *)&client, &len);

    int n = recv(clientSock, ip, sizeof(ip) - 1, 0);

    if (n <= 0)
    {
        printf("No IP received\n");
        close(clientSock);
        close(serverSock);
        return 1;
    }

    ip[n] = '\0';

    printf("Received IP: %s\n", ip);

    struct in_addr addr;

    if (inet_pton(AF_INET, ip, &addr) != 1)
    {
        strcpy(result, "Invalid IP address");
    }
    else
    {
        unsigned int value = ntohl(addr.s_addr);
        int first = (value >> 24) & 255;
        int second = (value >> 16) & 255;

        char className[30];
        char type[30];

        // Find IP class
        if (first == 0)
            strcpy(className, "Reserved");
        else if (first <= 127)
            strcpy(className, "Class A");
        else if (first <= 191)
            strcpy(className, "Class B");
        else if (first <= 223)
            strcpy(className, "Class C");
        else if (first <= 239)
            strcpy(className, "Class D");
        else
            strcpy(className, "Class E");

        // Find IP type
        if (value == 0xFFFFFFFF)
            strcpy(type, "Limited Broadcast");
        else if (first == 127)
            strcpy(type, "Loopback");
        else if (first == 169 && second == 254)
            strcpy(type, "Link-local");
        else if (first == 10 ||
                 (first == 172 && second >= 16 && second <= 31) ||
                 (first == 192 && second == 168))
            strcpy(type, "Private");
        else if (first >= 224)
            strcpy(type, "Multicast/Reserved");
        else if (first == 0)
            strcpy(type, "Reserved");
        else
            strcpy(type, "Public");

        sprintf(result, "IP Address: %s\nClass: %s\nType: %s",
                ip, className, type);
    }

    printf("\n%s\n", result);

    send(clientSock, result, strlen(result) + 1, 0);

    close(clientSock);
    close(serverSock);

    return 0;
}
