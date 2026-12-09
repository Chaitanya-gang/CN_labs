#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    char msg[1024];
    struct sockaddr_in receiver;
    socklen_t len = sizeof(receiver);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    while (1) {
        printf("Sender: ");
        fgets(msg, sizeof(msg), stdin);
        msg[strcspn(msg, "\n")] = '\0';

        sendto(sock, msg, strlen(msg) + 1, 0,
               (struct sockaddr *)&receiver, len);

        if (strcmp(msg, "bye") == 0)
            break;

        recvfrom(sock, msg, sizeof(msg), 0,
                 (struct sockaddr *)&receiver, &len);
        printf("Receiver: %s\n", msg);

        if (strcmp(msg, "bye") ==  0)
            break;
    }

    close(sock);
    return 0;
}