#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>

using namespace std;

#define PORT 8080

int main()
{
    int clientSocket;

    sockaddr_in serverAddr{};

    // Create socket
    clientSocket =
        socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1)
    {
        cout << "Socket creation failed\n";
        return 1;
    }

    // Server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);

    inet_pton(
        AF_INET,
        "127.0.0.1",
        &serverAddr.sin_addr);

    // Connect
    if (connect(
            clientSocket,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr)) < 0)
    {
        cout << "Connection failed\n";
        return 1;
    }

    cout << "====================================\n";
    cout << "        SUBNETTING CLIENT\n";
    cout << "====================================\n";

    cout << "\n1. Fixed Size Subnetting (FLSM)\n";
    cout << "2. Variable Size Subnetting (VLSM)\n";

    int mode;

    cout << "\nEnter choice: ";
    cin >> mode;

    string ip;
    int prefix;

    cout << "Enter Network IP: ";
    cin >> ip;

    cout << "Enter Original Prefix: /";
    cin >> prefix;

    stringstream request;

    request << mode << " "
            << ip << " "
            << prefix << " ";

    // ------------------------------------------------
    // FLSM
    // ------------------------------------------------

    if (mode == 1)
    {
        int subnets;

        cout << "Enter Number of Subnets: ";
        cin >> subnets;

        request << subnets;
    }

    // ------------------------------------------------
    // VLSM
    // ------------------------------------------------

    else if (mode == 2)
    {
        int n;

        cout << "Enter Number of Subnets: ";
        cin >> n;

        request << n << " ";

        cout << "\nEnter required hosts:\n";

        for (int i = 0; i < n; i++)
        {
            int hosts;

            cout << "Subnet "
                 << i + 1
                 << " hosts: ";

            cin >> hosts;

            request << hosts << " ";
        }
    }

    else
    {
        cout << "Invalid choice\n";
        close(clientSocket);
        return 1;
    }

    // Send request
    string data = request.str();

    send(
        clientSocket,
        data.c_str(),
        data.size(),
        0);

    // Receive result
    char buffer[8192];

    memset(buffer, 0, sizeof(buffer));

    int bytes =
        recv(
            clientSocket,
            buffer,
            sizeof(buffer) - 1,
            0);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';

        cout << "\n====================================\n";
        cout << "          SUBNETTING RESULT\n";
        cout << "====================================\n";

        cout << buffer;
    }

    close(clientSocket);

    return 0;
}