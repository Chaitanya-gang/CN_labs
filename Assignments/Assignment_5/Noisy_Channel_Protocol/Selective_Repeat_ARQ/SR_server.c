
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_FRAMES 100

#define I_FRAME 'I'
#define S_FRAME 'S'
#define U_FRAME 'U'

#define RR 1
#define SREJ 2
#define SABM 1
#define UA 2
#define DISC 3

typedef struct
{
    char type;
    int control;
    int seq;
    char data[100];
} Frame;

int sendAll(int sock, void *buf, int size)
{
    int sent = 0;
    while (sent < size)
    {
        int n = send(sock, (char *)buf + sent,
                     size - sent, 0);
        if (n <= 0) return -1;
        sent += n;
    }
    return sent;
}

int recvAll(int sock, void *buf, int size)
{
    int received = 0;
    while (received < size)
    {
        int n = recv(sock, (char *)buf + received,
                     size - received, 0);
        if (n <= 0) return -1;
        received += n;
    }
    return received;
}

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    int packets, window_size;
    int received[MAX_FRAMES] = {0};
    int expected = 0;

    Frame frame, response;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket error");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server,
             sizeof(server)) < 0)
    {
        perror("Bind error");
        close(server_fd);
        return 1;
    }

    listen(server_fd, 5);

    printf("===== SELECTIVE REPEAT SERVER =====\n");
    printf("Waiting for client...\n");

    client_fd = accept(server_fd,
                       (struct sockaddr *)&client, &len);

    if (client_fd < 0)
    {
        perror("Accept error");
        close(server_fd);
        return 1;
    }

    printf("Client connected.\n");

    if (recvAll(client_fd, &packets, sizeof(int)) < 0 ||
        recvAll(client_fd, &window_size, sizeof(int)) < 0)
        return 1;

    if (packets <= 0 || packets > MAX_FRAMES ||
        window_size <= 0 || window_size > packets)
    {
        printf("Invalid parameters.\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    printf("Total packets: %d\n", packets);
    printf("Window size: %d\n\n", window_size);

    // Connection establishment
    if (recvAll(client_fd, &frame, sizeof(frame)) < 0)
        return 1;

    if (frame.type == U_FRAME && frame.control == SABM)
    {
        printf("SABM received.\n");

        memset(&response, 0, sizeof(response));
        response.type = U_FRAME;
        response.control = UA;

        sendAll(client_fd, &response, sizeof(response));

        printf("UA sent. Connection established.\n");
    }
    else
    {
        printf("Invalid connection request.\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    // Receive data frames
    while (expected < packets)
    {
        if (recvAll(client_fd, &frame, sizeof(frame)) < 0)
            break;

        if (frame.type == U_FRAME && frame.control == DISC)
        {
            printf("Unexpected DISC before completion.\n");
            break;
        }

        if (frame.type != I_FRAME)
            continue;

        int seq = frame.seq;

        printf("\nReceived Packet %d\n", seq);

        if (seq < 0 || seq >= packets)
            continue;

        // Accept frames inside receiver window
        if (seq >= expected &&
            seq < expected + window_size)
        {
            if (!received[seq])
            {
                received[seq] = 1;

                printf("Packet %d accepted and buffered.\n",
                       seq);
                printf("Data: %s\n", frame.data);
            }
            else
            {
                printf("Duplicate Packet %d received.\n", seq);
            }
        }
        else if (seq < expected)
        {
            printf("Duplicate old packet %d received.\n", seq);
        }
        else
        {
            printf("Packet outside receiver window.\n");
        }

        // Send individual ACK
        memset(&response, 0, sizeof(response));
        response.type = S_FRAME;
        response.control = RR;
        response.seq = seq;

        sendAll(client_fd, &response, sizeof(response));

        printf("ACK %d sent.\n", seq);

        // Move receiver window forward
        while (expected < packets && received[expected])
        {
            printf("Packet %d delivered in order.\n", expected);
            expected++;
        }

        // Request the next missing packet if later
        // packets are already buffered
        int later_found = 0;

        for (int j = expected + 1;
             j < packets && j < expected + window_size;
             j++)
        {
            if (received[j])
            {
                later_found = 1;
                break;
            }
        }

        if (later_found && expected < packets)
        {
            memset(&response, 0, sizeof(response));
            response.type = S_FRAME;
            response.control = SREJ;
            response.seq = expected;

            sendAll(client_fd, &response, sizeof(response));

            printf("SREJ sent for missing Packet %d.\n",
                   expected);
        }
    }

    if (expected == packets)
    {
        printf("\nAll packets received successfully.\n");

        // Connection termination
        if (recvAll(client_fd, &frame, sizeof(frame)) > 0 &&
            frame.type == U_FRAME && frame.control == DISC)
        {
            memset(&response, 0, sizeof(response));
            response.type = U_FRAME;
            response.control = UA;

            sendAll(client_fd, &response, sizeof(response));

            printf("DISC received. UA sent.\n");
            printf("Connection terminated.\n");
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;
}
