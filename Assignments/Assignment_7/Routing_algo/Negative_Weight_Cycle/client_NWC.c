
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 20

typedef struct {
    int src, dest, weight;
} Edge;

typedef struct {
    int V, E, source;
    Edge edges[MAX];
} Request;

typedef struct {
    int status;
    long long dist[MAX];
} Response;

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

int receiveAll(int sock, void *data, size_t size) {
    size_t total = 0;

    while (total < size) {
        ssize_t n = recv(sock, (char *)data + total,
                         size - total, 0);
        if (n <= 0) return 0;
        total += n;
    }
    return 1;
}

int main() {
    int sock;
    struct sockaddr_in serverAddr;
    Request req;
    Response res;

    printf("Enter number of vertices: ");
    scanf("%d", &req.V);

    if (req.V < 1 || req.V > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter number of edges: ");
    scanf("%d", &req.E);

    if (req.E < 0 || req.E > MAX) {
        printf("Invalid number of edges.\n");
        return 1;
    }

    printf("\nEnter source, destination and weight:\n");

    for (int i = 0; i < req.E; i++) {
        printf("Edge %d: ", i + 1);
        scanf("%d %d %d",
              &req.edges[i].src,
              &req.edges[i].dest,
              &req.edges[i].weight);
    }

    printf("\nEnter source vertex: ");
    scanf("%d", &req.source);

    if (req.source < 0 || req.source >= req.V) {
        printf("Invalid source vertex.\n");
        return 1;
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

    // Send graph information to server
    if (!sendAll(sock, &req, sizeof(req))) {
        printf("Sending failed.\n");
        close(sock);
        return 1;
    }

    // Receive result from server
    if (!receiveAll(sock, &res, sizeof(res))) {
        printf("Receiving failed.\n");
        close(sock);
        return 1;
    }

    printf("\n===== BELLMAN-FORD RESULT =====\n");

    if (res.status == 1) {
        printf("Negative weight cycle detected!\n");
    }
    else if (res.status == 0) {
        printf("No negative weight cycle detected.\n");

        printf("\nVertex\tDistance from Source\n");

        for (int i = 0; i < req.V; i++) {
            if (res.dist[i] >= (long long)1 << 60)
                printf("%d\tINF\n", i);
            else
                printf("%d\t%lld\n", i, res.dist[i]);
        }
    }
    else {
        printf("Invalid input received by server.\n");
    }

    close(sock);
    return 0;
}
