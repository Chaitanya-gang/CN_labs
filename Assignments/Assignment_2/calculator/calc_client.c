#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sock;
    struct sockaddr_in server;

    float a, b, result;
    char operation;
    int choice;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Connected to server.\n");

    do
    {
        printf("\n----- CALCULATOR -----\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        // Send choice to server
        send(sock, &choice, sizeof(choice), 0);

        if (choice >= 1 && choice <= 4)
        {
            printf("Enter first number: ");
            scanf("%f", &a);

            printf("Enter operator (+, -, *, /): ");
            scanf(" %c", &operation);

            printf("Enter second number: ");
            scanf("%f", &b);

            // Send data
            send(sock, &a, sizeof(a), 0);
            send(sock, &b, sizeof(b), 0);
            send(sock, &operation, sizeof(operation), 0);

            // Receive result
            recv(sock, &result, sizeof(result), 0);

            printf("Result = %.2f\n", result);
        }

    } while (choice != 5);

    printf("Calculator closed.\n");

    close(sock);

    return 0;
}