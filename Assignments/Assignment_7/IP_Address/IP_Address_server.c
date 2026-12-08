#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int server, client;
    struct sockaddr_in addr;

    char ip[20];
    char result[2000];

    int a, b, c, d;
    int n;

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));

    listen(server, 5);

    printf("Waiting for sender...\n");

    client = accept(server, NULL, NULL);

    n = recv(client, ip, sizeof(ip) - 1, 0);
    ip[n] = '\0';

    printf("\nIP Address: %s\n", ip);

    /* Validate IP */
    if (sscanf(ip, "%d.%d.%d.%d", &a, &b, &c, &d) != 4 ||
        a < 0 || a > 255 ||
        b < 0 || b > 255 ||
        c < 0 || c > 255 ||
        d < 0 || d > 255)
    {
        printf("\nINVALID IP ADDRESS!\n");

        snprintf(result, sizeof(result),
                 "\nINVALID IP ADDRESS!\n");

        send(client, result, strlen(result) + 1, 0);

        close(client);
        close(server);

        return 0;
    }

    /* Clear result buffer */
    result[0] = '\0';

    /* Class A */
    if (a >= 1 && a <= 126)
    {
        snprintf(result, sizeof(result),
            "\n--------- RESULT ---------\n"
            "Class       : A\n"
            "NID bits    : 8\n"
            "HID bits    : 24\n"
            "Networks    : 126\n"
            "Hosts       : 16777214\n"
            "Network     : %d.0.0.0\n"
            "IP Range    : %d.0.0.1 - %d.255.255.254\n"
            "LBA         : 255.255.255.255\n"
            "DBA         : %d.255.255.255\n"
            "--------------------------\n",
            a, a, a, a);
    }

    /* Class B */
    else if (a >= 128 && a <= 191)
    {
        snprintf(result, sizeof(result),
            "\n--------- RESULT ---------\n"
            "Class       : B\n"
            "NID bits    : 16\n"
            "HID bits    : 16\n"
            "Networks    : 16384\n"
            "Hosts       : 65534\n"
            "Network     : %d.%d.0.0\n"
            "IP Range    : %d.%d.0.1 - %d.%d.255.254\n"
            "LBA         : 255.255.255.255\n"
            "DBA         : %d.%d.255.255\n"
            "--------------------------\n",
            a, b,
            a, b, a, b,
            a, b);
    }

    /* Class C */
    else if (a >= 192 && a <= 223)
    {
        snprintf(result, sizeof(result),
            "\n--------- RESULT ---------\n"
            "Class       : C\n"
            "NID bits    : 24\n"
            "HID bits    : 8\n"
            "Networks    : 2097152\n"
            "Hosts       : 254\n"
            "Network     : %d.%d.%d.0\n"
            "IP Range    : %d.%d.%d.1 - %d.%d.%d.254\n"
            "LBA         : 255.255.255.255\n"
            "DBA         : %d.%d.%d.255\n"
            "--------------------------\n",
            a, b, c,
            a, b, c, a, b, c,
            a, b, c);
    }

    /* Class D */
    else if (a >= 224 && a <= 239)
    {
        snprintf(result, sizeof(result),
            "\n--------- RESULT ---------\n"
            "Class       : D\n"
            "Type        : Multicast\n"
            "NID bits    : Not applicable\n"
            "HID bits    : Not applicable\n"
            "Networks    : Not applicable\n"
            "Hosts       : Not applicable\n"
            "LBA         : Not applicable\n"
            "DBA         : Not applicable\n"
            "--------------------------\n");
    }

    /* Class E */
    else
    {
        snprintf(result, sizeof(result),
            "\n--------- RESULT ---------\n"
            "Class       : E\n"
            "Type        : Experimental / Reserved\n"
            "NID bits    : Not applicable\n"
            "HID bits    : Not applicable\n"
            "Networks    : Not applicable\n"
            "Hosts       : Not applicable\n"
            "LBA         : Not applicable\n"
            "DBA         : Not applicable\n"
            "--------------------------\n");
    }

    /* Print result on SERVER */
    printf("%s", result);

    /* Send result to CLIENT */
    send(client, result, strlen(result) + 1, 0);

    close(client);
    close(server);

    return 0;
}