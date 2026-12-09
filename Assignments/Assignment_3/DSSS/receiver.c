#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// for (int i = 0; i + pn_size <= n; i += pn_size)
// {
//     int ones = 0;

//     for (int j = 0; j < pn_size; j++)
//     {
//         int chip = spread[i + j] - '0';
//         int decoded = chip ^ pn[j];

//         if (decoded == 1)
//             ones++;
//     }

//     int bit = (ones > 5) ? 1 : 0;
//     data[data_index++] = bit + '0';
// }

// data[data_index] = '\0';
// int main()
{
    int sock;
    struct sockaddr_in receiver, sender;
    socklen_t len = sizeof(sender);

    char spread[1100];
    char data[100];

    // 11-chip PN sequence
    int pn[] = {1, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0};
    int pn_size = 11;

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Receiver address
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(sock, (struct sockaddr *)&receiver,
             sizeof(receiver)) < 0)
    {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    printf("Waiting for spread data...\n");

    // Receive spread data
    int n = recvfrom(sock,
                     spread,
                     sizeof(spread) - 1,
                     0,
                     (struct sockaddr *)&sender,
                     &len);

    if (n < 0)
    {
        perror("Receive failed");
        close(sock);
        return 1;
    }

    spread[n] = '\0';

    printf("Received Spread Data: %s\n", spread);

    int data_index = 0;

    // Every 11 chips represent one original bit
    for (int i = 0; i < n; i += pn_size)
    {
        // Take the first chip of the group
        int received_bit = spread[i] - '0';

        // Recover original bit
        int original_bit = received_bit ^ pn[0];

        data[data_index++] = original_bit + '0';
    }

    data[data_index] = '\0';

    printf("De-spread Data: %s\n", data);

    close(sock);

    return 0;
}