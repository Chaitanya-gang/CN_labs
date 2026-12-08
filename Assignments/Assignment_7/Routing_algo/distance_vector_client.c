
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 10

int sendAll(int sock, const void *data, size_t size) {
    size_t total = 0;
    while (total < size) {
        ssize_t n = send(sock, (const char *)data + total,
                         size - total, 0);
        if (n <= 0) return 0;
        total += n;
    }
    return 1;
}

int receiveAllResponse(int sock) {
    char buffer[1024];
    ssize_t n;

    while ((n = recv(sock, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[n] = '\0';
        printf("%s", buffer);
    }

    return 1;
}

int main() {
    int sock;
    struct sockaddr_in serverAddr;
    int n;
    int graph[MAX][MAX] = {0};

    printf("Enter number of routers (1-%d): ", MAX);
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of routers.\n");
        return 1;
    }

    printf("\nEnter cost matrix:\n");
    printf("Enter 0 if there is no direct link.\n\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("Cost from Router %d to Router %d: ", i, j);
            scanf("%d", &graph[i][j]);
        }
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serverAddr,
                sizeof(serverAddr)) < 0) {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    // Send number of routers and complete matrix
    if (!sendAll(sock, &n, sizeof(n)) ||
        !sendAll(sock, graph, sizeof(graph))) {
        printf("Sending data failed.\n");
        close(sock);
        return 1;
    }

    printf("\nWaiting for routing tables...\n\n");

    // Receive routing tables from server
    receiveAllResponse(sock);

    close(sock);
    return 0;
}
