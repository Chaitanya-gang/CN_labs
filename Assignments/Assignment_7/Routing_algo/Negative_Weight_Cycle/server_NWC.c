
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 20
#define INF (LLONG_MAX / 4)

typedef struct {
    int src, dest, weight;
} Edge;

typedef struct {
    int V, E, source;
    Edge edges[MAX];
} Request;

typedef struct {
    int status;  // -1 = invalid, 0 = no cycle, 1 = cycle
    long long dist[MAX];
} Response;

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

void bellmanFord(Request req, Response *res) {
    int V = req.V;
    int E = req.E;

    for (int i = 0; i < V; i++)
        res->dist[i] = INF;

    res->dist[req.source] = 0;

    // Relax all edges V-1 times
    for (int i = 1; i <= V - 1; i++) {
        int changed = 0;

        for (int j = 0; j < E; j++) {
            int u = req.edges[j].src;
            int v = req.edges[j].dest;
            int w = req.edges[j].weight;

            if (res->dist[u] != INF &&
                res->dist[u] + w < res->dist[v]) {

                res->dist[v] = res->dist[u] + w;
                changed = 1;
            }
        }

        if (!changed)
            break;
    }

    // Check for negative weight cycle
    for (int j = 0; j < E; j++) {
        int u = req.edges[j].src;
        int v = req.edges[j].dest;
        int w = req.edges[j].weight;

        if (res->dist[u] != INF &&
            res->dist[u] + w < res->dist[v]) {

            res->status = 1;
            return;
        }
    }

    res->status = 0;
}

int main() {
    int serverSock, clientSock;
    struct sockaddr_in serverAddr;
    Request req;
    Response res;

    serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSock, (struct sockaddr *)&serverAddr,
             sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        close(serverSock);
        return 1;
    }

    listen(serverSock, 5);
    printf("Server waiting on port %d...\n", PORT);

    clientSock = accept(serverSock, NULL, NULL);
    if (clientSock < 0) {
        perror("Accept failed");
        close(serverSock);
        return 1;
    }

    printf("Client connected.\n");

    if (!receiveAll(clientSock, &req, sizeof(req))) {
        printf("Failed to receive data.\n");
        close(clientSock);
        close(serverSock);
        return 1;
    }

    memset(&res, 0, sizeof(res));

    // Validate input
    if (req.V < 1 || req.V > MAX ||
        req.E < 0 || req.E > MAX ||
        req.source < 0 || req.source >= req.V) {

        res.status = -1;
    } else {
        int valid = 1;

        for (int i = 0; i < req.E; i++) {
            if (req.edges[i].src < 0 ||
                req.edges[i].src >= req.V ||
                req.edges[i].dest < 0 ||
                req.edges[i].dest >= req.V) {
                valid = 0;
                break;
            }
        }

        if (valid)
            bellmanFord(req, &res);
        else
            res.status = -1;
    }

    if (res.status == 1)
        printf("Negative weight cycle detected!\n");
    else if (res.status == 0)
        printf("No negative weight cycle detected.\n");
    else
        printf("Invalid input received.\n");

    sendAll(clientSock, &res, sizeof(res));

    close(clientSock);
    close(serverSock);

    return 0;
}
