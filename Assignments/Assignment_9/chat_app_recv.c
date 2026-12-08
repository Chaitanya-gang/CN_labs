#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    char msg[1024];
    struct sockaddr_in server, sender;
    socklen_t len = sizeof(sender);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Receiver waiting for messages...\n");

    while (1) {
        recvfrom(sock, msg, sizeof(msg), 0,
                 (struct sockaddr *)&sender, &len);
        printf("Sender: %s\n", msg);

        if (strcmp(msg, "bye") == 0)
            break;

        printf("Receiver: ");
        fgets(msg, sizeof(msg), stdin);
        msg[strcspn(msg, "\n")] = '\0';

        sendto(sock, msg, strlen(msg) + 1, 0,
               (struct sockaddr *)&sender, len);

        if (strcmp(msg, "bye") == 0)
            break;
    }

    close(sock);
    return 0;
}