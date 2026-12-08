
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 8083

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    int total_frames, window_size;
    int frame, ack;
    int expected_frame = 0;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket creation failed");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server,
             sizeof(server)) < 0)
    {
        perror("Bind failed");
        exit(1);
    }

    listen(server_fd, 5);

    printf("===== GO-BACK-N SERVER =====\n");
    printf("Waiting for client...\n");

    client_fd = accept(server_fd,
                       (struct sockaddr *)&client, &len);

    recv(client_fd, &total_frames, sizeof(int), MSG_WAITALL);
    recv(client_fd, &window_size, sizeof(int), MSG_WAITALL);

    printf("Total Frames: %d\n", total_frames);
    printf("Window Size: %d\n\n", window_size);

    while (expected_frame < total_frames)
    {
        if (recv(client_fd, &frame, sizeof(int),
                 MSG_WAITALL) <= 0)
            break;

        printf("Received Frame %d\n", frame);

        if (frame == expected_frame)
        {
            printf("Frame %d accepted\n", frame);

            expected_frame++;
        }
        else
        {
            printf("Frame discarded. Expected %d\n",
                   expected_frame);
        }

        ack = expected_frame - 1;

        send(client_fd, &ack, sizeof(int), 0);

        printf("Sent cumulative ACK %d\n\n", ack);
    }

    printf("All frames received successfully.\n");

    close(client_fd);
    close(server_fd);

    return 0;
}
