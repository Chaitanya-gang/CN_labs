
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

struct Data
{
    char data[17];
    char gen[17];
};

struct Result
{
    char rem[17];
    char code[40];
    char check[17];
    char error[17];
};

// TCP send all data
void sendAll(int s, void *buf, int size)
{
    int n = 0;
    while (n < size)
        n += send(s, (char *)buf + n, size - n, 0);
}

// TCP receive all data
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

// CRC XOR division
void divide(char bits[], char gen[], char rem[])
{
    char temp[40];
    strcpy(temp, bits);

    int n = strlen(temp);
    int g = strlen(gen);

    for (int i = 0; i <= n - g; i++)
    {
        if (temp[i] == '1')
        {
            for (int j = 0; j < g; j++)
                temp[i+j] = (temp[i+j] == gen[j]) ? '0' : '1';
        }
    }

    strcpy(rem, temp + n - g + 1);
}

int main()
{
    int s, c;
    struct sockaddr_in server;
    struct Data d;
    struct Result r = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&server, sizeof(server));
    listen(s, 5);

    printf("Server waiting...\n");

    c = accept(s, NULL, NULL);

    recvAll(c, &d, sizeof(d));

    printf("Data: %s\n", d.data);
    printf("Generator: %s\n", d.gen);

    // Append zeros
    char temp[40];
    strcpy(temp, d.data);

    int g = strlen(d.gen);

    for (int i = 0; i < g - 1; i++)
        strcat(temp, "0");

    // Calculate CRC
    divide(temp, d.gen, r.rem);

    // Generate codeword
    strcpy(r.code, d.data);
    strcat(r.code, r.rem);

    // Check original codeword
    divide(r.code, d.gen, r.check);

    // Introduce error
    int pos = strlen(r.code) - 1;

    char corrupted[40];
    strcpy(corrupted, r.code);

    corrupted[pos] = (corrupted[pos] == '0') ? '1' : '0';

    divide(corrupted, d.gen, r.error);

    printf("CRC Remainder: %s\n", r.rem);
    printf("Codeword: %s\n", r.code);
    printf("Corrupted: %s\n", corrupted);

    // Send results
    sendAll(c, &r, sizeof(r));

    printf("Result sent!\n");

    close(c);
    close(s);

    return 0;
}
