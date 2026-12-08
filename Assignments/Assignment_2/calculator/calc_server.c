#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    float a, b, result;
    char operation;
    int choice;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 5);

    printf("Server waiting for connection...\n");

    client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len);

    printf("Client connected.\n");

    do
    {
        // Receive choice
        recv(client_fd, &choice, sizeof(choice), 0);

        if (choice != 5)
        {
            // Receive numbers and operator
            recv(client_fd, &a, sizeof(a), 0);
            recv(client_fd, &b, sizeof(b), 0);
            recv(client_fd, &operation, sizeof(operation), 0);

            switch (operation)
            {
                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if (b != 0)
                        result = a / b;
                    else
                        result = 0;
                    break;

                default:
                    result = 0;
            }

            send(client_fd, &result, sizeof(result), 0);

            printf("Result = %.2f\n", result);
        }

    } while (choice != 5);

    printf("Client disconnected.\n");

    close(client_fd);
    close(server_fd);

    return 0;
}