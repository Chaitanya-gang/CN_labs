
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080 // Port number for TCP connection

struct Data
{
    char data[17]; // Because the array can store 16 characters plus one null character ('\0').
    char gen[17];
};
// //Variable	Purpose
// data[17]	Original binary data
// gen[17]	CRC generator polynomial

struct Result
{
    char rem[17];
    char code[40];
    char check[17];
    char error[17];
};
//Variable	Meaning
// rem	CRC remainder
// code	Generated codeword
// check	Remainder when checking the original codeword
// error	Remainder after introducing an error

void sendAll(int s, void *buf, int size) // TCP send all data
{
    int n = 0; // Initialize the number of bytes sent to 0
    while (n < size) // Continue sending until all bytes are sent
        n += send(s, (char *)buf + n, size - n, 0); // Send the remaining bytes and update the number of bytes sent
}

//Parameter	Meaning
// s	Connected socket
// (char *)buf + n	Address of remaining data
// size - n	Remaining bytes
// 0	Default flags

void recvAll(int s, void *buf, int size)
{
    int n = 0;
    while (n < size)
    {
        int r = recv(s, (char *)buf + n, size - n, 0);
        if (r <= 0)
            return;
        n += r;
    }
}

// Parameter	Meaning
// s	Connected socket
// (char *)buf + n	Address where remaining data is stored
// size - n	Remaining bytes to receive
// 0	Default flags

int main()
{
    int s;
    struct sockaddr_in server;

    struct Data d = {0};
    struct Result r = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (struct sockaddr *)&server, sizeof(server));

    printf("Enter 16-bit data: ");
    scanf("%16s", d.data);

    printf("Enter generator: ");
    scanf("%16s", d.gen);

    // Send data
    sendAll(s, &d, sizeof(d));

    // Receive result
    recvAll(s, &r, sizeof(r));

    printf("\n--- CRC RESULTS ---\n");

    printf("Original Data: %s\n", d.data);
    printf("Remainder: %s\n", r.rem);
    printf("Codeword: %s\n", r.code);

    printf("\n--- ERROR DETECTION ---\n");

    printf("Original Check: %s\n", r.check);

    if (strspn(r.check, "0") == strlen(r.check))
        printf("No error detected\n");
    else
        printf("Error detected\n");

    printf("Corrupted Check: %s\n", r.error);

    if (strspn(r.error, "0") == strlen(r.error))
        printf("No error detected\n");
    else
        printf("Error detected\n");

    close(s);

    return 0;
}
