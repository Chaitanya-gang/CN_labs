
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 8083
#define TIMEOUT 3

int main()
{
    int sock;
    struct sockaddr_in server;

    int total_frames, window_size;
    int base = 0, nextseq = 0;
    int frame, ack;
    int lost_frame;
    int dropped = 0;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        perror("Connection failed");
        exit(1);
    }

    printf("===== GO-BACK-N CLIENT =====\n");

    printf("Enter total frames: ");
    scanf("%d", &total_frames);

    printf("Enter window size: ");
    scanf("%d", &window_size);

    printf("Enter frame number to simulate loss (-1 for none): ");
    scanf("%d", &lost_frame);

    if (total_frames <= 0 || window_size <= 0 ||
        lost_frame >= total_frames || lost_frame < -1)
    {
        printf("Invalid input.\n");
        close(sock);
        return 1;
    }

    send(sock, &total_frames, sizeof(int), 0);
    send(sock, &window_size, sizeof(int), 0);

    while (base < total_frames)
    {
        // Send frames within the window
        while (nextseq < base + window_size &&
               nextseq < total_frames)
        {
            frame = nextseq;

            if (frame == lost_frame && !dropped)
            {
                printf("\nSimulating loss of Frame %d\n", frame);
                dropped = 1;
            }
            else
            {
                printf("Sending Frame %d\n", frame);
                send(sock, &frame, sizeof(int), 0);
            }

            nextseq++;
        }

        // Wait for cumulative ACK with timeout
        fd_set readfds;
        struct timeval tv;

        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);

        tv.tv_sec = TIMEOUT;
        tv.tv_usec = 0;

        int ready = select(sock + 1, &readfds,
                           NULL, NULL, &tv);

        if (ready > 0)
        {
            if (recv(sock, &ack, sizeof(int),
                     MSG_WAITALL) <= 0)
                break;

            printf("Received ACK %d\n", ack);

            if (ack >= base && ack < nextseq)
            {
                base = ack + 1;
            }
        }
        else if (ready == 0)
        {
            printf("\nTIMEOUT! Go-Back-N retransmission\n");

            // Retransmit all unacknowledged frames
            for (int i = base; i < nextseq; i++)
            {
                printf("Retransmitting Frame %d\n", i);
                send(sock, &i, sizeof(int), 0);
            }
        }
        else
        {
            perror("select failed");
            break;
        }
    }

    if (base == total_frames)
        printf("\nAll frames transmitted successfully.\n");

    close(sock);
    return 0;
}
