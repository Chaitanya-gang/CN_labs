
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <math.h>

int main()
{
    int s, c;
    struct sockaddr_in server, client;
    char buffer[100], result[2000];

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr*)&server, sizeof(server));
    listen(s, 5);

    printf("Server waiting...\n");

    c = accept(s, NULL, NULL);

    recv(c, buffer, sizeof(buffer), 0);

    char ip[20];
    int prefix, subnets;

    sscanf(buffer, "%s %d %d", ip, &prefix, &subnets);

    int bits = 0;
    while (pow(2, bits) < subnets)
        bits++;

    int newPrefix = prefix + bits;
    int hostBits = 32 - newPrefix;

    unsigned int mask = (0xFFFFFFFF << hostBits);
    unsigned int network;

    inet_pton(AF_INET, ip, &network);
    network = ntohl(network);

    network = network & (0xFFFFFFFF << (32 - prefix));

    struct in_addr addr;
    addr.s_addr = htonl(mask);

    char subnetMask[20];
    strcpy(subnetMask, inet_ntoa(addr));

    int hosts = pow(2, hostBits) - 2;

    sprintf(result,
        "Original Prefix: /%d\n"
        "Borrowed Bits: %d\n"
        "New Prefix: /%d\n"
        "Subnet Mask: %s\n"
        "Number of Subnets: %d\n"
        "Hosts per Subnet: %d\n\n"
        "Subnet Addresses:\n",
        prefix, bits, newPrefix, subnetMask,
        (int)pow(2, bits), hosts);

    unsigned int block = 1U << hostBits;

    for (int i = 0; i < (1 << bits); i++)
    {
        addr.s_addr = htonl(network + i * block);

        strcat(result, inet_ntoa(addr));
        strcat(result, "\n");
    }

    send(c, result, strlen(result) + 1, 0);

    printf("Result sent to client.\n");

    close(c);
    close(s);

    return 0;
}
