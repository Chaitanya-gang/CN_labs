
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 10
#define INF 9999

int receiveAll(int sock, void *data, size_t size) {
    size_t total = 0;
    while (total < size) {
        ssize_t n = recv(sock, (char *)data + total, size - total, 0);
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

void distanceVector(int graph[MAX][MAX], int n,
                    char *output, size_t outputSize) {

    int dist[MAX][MAX];
    int nextHop[MAX][MAX];
    int newDist[MAX][MAX];
    int newHop[MAX][MAX];

    int i, j, k, round;
    int changed;
    size_t used = 0;

    // Step 1: Initialize routing tables
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j) {
                dist[i][j] = 0;
                nextHop[i][j] = i;
            }
            else if (graph[i][j] > 0) {
                dist[i][j] = graph[i][j];
                nextHop[i][j] = j;
            }
            else {
                dist[i][j] = INF;
                nextHop[i][j] = -1;
            }
        }
    }

    // Step 2: Bellman-Ford Distance Vector updates
    for (round = 1; round < n; round++) {
        changed = 0;

        // Use previous iteration's distance vectors
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                newDist[i][j] = dist[i][j];
                newHop[i][j] = nextHop[i][j];
            }
        }

        // Each router exchanges information with its neighbours
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                for (k = 0; k < n; k++) {

                    // k must be a direct neighbour of i
                    if (graph[i][k] > 0 && dist[k][j] < INF) {

                        int cost = graph[i][k] + dist[k][j];

                        if (cost < newDist[i][j]) {
                            newDist[i][j] = cost;
                            newHop[i][j] = k;
                            changed = 1;
                        }
                    }
                }
            }
        }

        // Apply updated routing tables
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                dist[i][j] = newDist[i][j];
                nextHop[i][j] = newHop[i][j];
            }
        }

        if (!changed)
            break;
    }

    // Step 3: Display routing tables
    used += snprintf(output + used, outputSize - used,
                     "\n===== DISTANCE VECTOR ROUTING =====\n");

    for (i = 0; i < n; i++) {
        used += snprintf(output + used, outputSize - used,
                         "\nRouting Table of Router %d\n", i);

        used += snprintf(output + used, outputSize - used,
                         "Destination\tCost\tNext Hop\n");

        for (j = 0; j < n; j++) {
            if (dist[i][j] == INF) {
                used += snprintf(output + used,
                                 outputSize - used,
                                 "%d\t\tINF\t-\n", j);
            } else if (i == j) {
                used += snprintf(output + used,
                                 outputSize - used,
                                 "%d\t\t0\t-\n", j);
            } else {
                used += snprintf(output + used,
                                 outputSize - used,
                                 "%d\t\t%d\t%d\n",
                                 j, dist[i][j], nextHop[i][j]);
            }
        }
    }
}

int main() {
    int serverSock, clientSock;
    struct sockaddr_in serverAddr;
    int n;
    int graph[MAX][MAX] = {0};
    char output[8192] = {0};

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
    printf("Distance Vector Server waiting on port %d...\n", PORT);

    clientSock = accept(serverSock, NULL, NULL);
    if (clientSock < 0) {
        perror("Accept failed");
        close(serverSock);
        return 1;
    }

    if (!receiveAll(clientSock, &n, sizeof(n)) ||
        n < 1 || n > MAX ||
        !receiveAll(clientSock, graph, sizeof(graph))) {
        printf("Invalid or incomplete client data.\n");
        close(clientSock);
        close(serverSock);
        return 1;
    }

    distanceVector(graph, n, output, sizeof(output));

    printf("%s\n", output);

    sendAll(clientSock, output, strlen(output));

    close(clientSock);
    close(serverSock);
    return 0;
}
