#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// int k = 0;

// for (int i = 0; i < strlen(data); i++)
// {
//     int bit = data[i] - '0';

//     for (int j = 0; j < pn_size; j++)
//     {
//         spread[k++] = (bit ^ pn[j]) + '0';
//     }
// }

// spread[k] = '\0';

int main()
{
    int sock;
    struct sockaddr_in receiver;

    char data[100];
    char spread[1100];

    // 11-chip PN sequence
    int pn[] = {1, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0};
    int pn_size = 11;

    // Create UDP socketh
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Receiver address
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Input binary data
    printf("Enter binary data: ");
    scanf("%s", data);

    int k = 0;

    // Spread every data bit
    for (int i = 0; i < strlen(data); i++)
    {
        int bit = data[i] - '0';

        // XOR data bit with all 11 PN bits
        for (int j = 0; j < pn_size; j++)
        {
            spread[k++] = (bit ^ pn[j]) + '0';
        }
    }

    // End the string
    spread[k] = '\0';

    // Display
    printf("\nOriginal Data : %s\n", data);
    printf("PN Sequence   : 10110111000\n");
    printf("Spread Data   : %s\n", spread);

    // Send spread data
    int result = sendto(
        sock,
        spread,
        strlen(spread),
        0,
        (struct sockaddr *)&receiver,
        sizeof(receiver)
    );

    if (result < 0)
    {
        perror("sendto failed");
        close(sock);
        return 1;
    }

    printf("Spread data sent successfully!\n");

    close(sock);

    return 0;
}