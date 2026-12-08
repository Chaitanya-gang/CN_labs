
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <time.h>

#define PORT 8080
#define MAX_FRAMES 100
#define TIMEOUT 2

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

double elapsed(struct timespec start, struct timespec end)
{
    return (end.tv_sec - start.tv_sec) +
           (end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main()
{
    int sock;
    struct sockaddr_in server;

    int bits, window_size, packets;
    int lost_count, x;

    int lost[MAX_FRAMES] = {0};
    int simulated[MAX_FRAMES] = {0};
    int acked[MAX_FRAMES] = {0};

    struct timespec lastSent[MAX_FRAMES];

    int base = 0;
    int nextseq = 0;
    int retransmissions = 0;

    Frame frame, response;

    printf("===== SELECTIVE REPEAT ARQ CLIENT =====\n");

    printf("Enter number of bits: ");
    scanf("%d", &bits);

    if (bits < 1 || bits > 7)
    {
        printf("Bits must be between 1 and 7.\n");
        return 1;
    }

    window_size = 1 << (bits - 1);

    printf("Window size = 2^(%d-1) = %d\n",
           bits, window_size);

    printf("Enter number of packets: ");
    scanf("%d", &packets);

    if (packets <= 0 || packets > MAX_FRAMES)
    {
        printf("Invalid packet count.\n");
        return 1;
    }

    printf("Enter number of lost packets: ");
    scanf("%d", &lost_count);

    if (lost_count < 0 || lost_count > packets)
    {
        printf("Invalid lost packet count.\n");
        return 1;
    }

    printf("Enter lost packet numbers (0-based):\n");

    for (int i = 0; i < lost_count; i++)
    {
        scanf("%d", &x);

        if (x < 0 || x >= packets)
        {
            printf("Invalid packet number.\n");
            return 1;
        }

        lost[x] = 1;
    }

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket error");
        return 1;
    }

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        perror("Connection error");
        close(sock);
        return 1;
    }

    printf("\nConnected to server.\n");

    sendAll(sock, &packets, sizeof(int));
    sendAll(sock, &window_size, sizeof(int));

    // Connection establishment
    memset(&frame, 0, sizeof(frame));

    frame.type = U_FRAME;
    frame.control = SABM;

    sendAll(sock, &frame, sizeof(frame));

    if (recvAll(sock, &response, sizeof(response)) < 0 ||
        response.type != U_FRAME || response.control != UA)
    {
        printf("Connection establishment failed.\n");
        close(sock);
        return 1;
    }

    printf("SABM sent. UA received.\n");
    printf("Connection established.\n");

    // Selective Repeat transmission
    while (base < packets)
    {
        // Fill sender window
        while (nextseq < base + window_size &&
               nextseq < packets)
        {
            int seq = nextseq;

            clock_gettime(CLOCK_MONOTONIC,
                          &lastSent[seq]);

            if (lost[seq] && !simulated[seq])
            {
                printf("\nPacket %d simulated as LOST.\n",
                       seq);

                simulated[seq] = 1;
            }
            else
            {
                memset(&frame, 0, sizeof(frame));

                frame.type = I_FRAME;
                frame.seq = seq;

                snprintf(frame.data, sizeof(frame.data),
                         "DATA%d", seq);

                if (sendAll(sock, &frame, sizeof(frame)) < 0)
                {
                    printf("Send error.\n");
                    close(sock);
                    return 1;
                }

                printf("Packet %d sent.\n", seq);
            }

            nextseq++;
        }

        // Wait for ACK / SREJ
        fd_set readfds;
        struct timeval tv;

        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);

        tv.tv_sec = 0;
        tv.tv_usec = 100000;

        int ready = select(sock + 1, &readfds,
                           NULL, NULL, &tv);

        if (ready < 0)
        {
            perror("Select error");
            break;
        }

        if (ready > 0)
        {
            if (recvAll(sock, &response,
                        sizeof(response)) < 0)
                break;

            // Individual positive ACK
            if (response.type == S_FRAME &&
                response.control == RR)
            {
                int seq = response.seq;

                if (seq >= 0 && seq < packets &&
                    seq < nextseq && !acked[seq])
                {
                    acked[seq] = 1;

                    printf("\nACK received for Packet %d\n",
                           seq);
                }
            }

            // Selective negative ACK
            else if (response.type == S_FRAME &&
                     response.control == SREJ)
            {
                int missing = response.seq;

                printf("\nSREJ received for Packet %d\n",
                       missing);

                if (missing >= base &&
                    missing < nextseq &&
                    !acked[missing])
                {
                    memset(&frame, 0, sizeof(frame));

                    frame.type = I_FRAME;
                    frame.seq = missing;

                    snprintf(frame.data, sizeof(frame.data),
                             "DATA%d", missing);

                    sendAll(sock, &frame, sizeof(frame));

                    clock_gettime(CLOCK_MONOTONIC,
                                  &lastSent[missing]);

                    retransmissions++;

                    printf("Selectively retransmitting Packet %d\n",
                           missing);
                }
            }
        }

        // Individual timeout checking
        struct timespec now;

        clock_gettime(CLOCK_MONOTONIC, &now);

        for (int i = base; i < nextseq; i++)
        {
            if (!acked[i] &&
                elapsed(lastSent[i], now) >= TIMEOUT)
            {
                printf("\nTIMEOUT for Packet %d\n", i);

                memset(&frame, 0, sizeof(frame));

                frame.type = I_FRAME;
                frame.seq = i;

                snprintf(frame.data, sizeof(frame.data),
                         "DATA%d", i);

                sendAll(sock, &frame, sizeof(frame));

                clock_gettime(CLOCK_MONOTONIC,
                              &lastSent[i]);

                retransmissions++;

                printf("Retransmitting only Packet %d\n", i);
            }
        }

        // Slide sender window
        while (base < packets && acked[base])
        {
            base++;
        }
    }

    // Connection termination
    memset(&frame, 0, sizeof(frame));

    frame.type = U_FRAME;
    frame.control = DISC;

    sendAll(sock, &frame, sizeof(frame));

    if (recvAll(sock, &response, sizeof(response)) > 0 &&
        response.type == U_FRAME &&
        response.control == UA)
    {
        printf("\nDISC sent. UA received.\n");
        printf("Connection closed successfully.\n");
    }

    // Summary
    printf("\n=====================================\n");
    printf("       TRANSMISSION SUMMARY\n");
    printf("=====================================\n");

    printf("Number of bits       : %d\n", bits);
    printf("Window size          : %d\n", window_size);
    printf("Total packets        : %d\n", packets);
    printf("Retransmissions      : %d\n", retransmissions);

    printf("=====================================\n");

    close(sock);

    return 0;
}
