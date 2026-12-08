#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

using namespace std;

#define PORT 8080

// Convert IP address to 32-bit integer
uint32_t ipToInt(string ip)
{
    uint32_t a, b, c, d;
    char dot;

    stringstream ss(ip);
    ss >> a >> dot >> b >> dot >> c >> dot >> d;

    return (a << 24) | (b << 16) | (c << 8) | d;
}

// Convert 32-bit integer to IP address
string intToIp(uint32_t ip)
{
    return to_string((ip >> 24) & 255) + "." +
           to_string((ip >> 16) & 255) + "." +
           to_string((ip >> 8) & 255) + "." +
           to_string(ip & 255);
}

// Convert prefix to subnet mask
string getMask(int prefix)
{
    uint32_t mask;

    if (prefix == 0)
        mask = 0;
    else
        mask = 0xFFFFFFFF << (32 - prefix);

    return intToIp(mask);
}

// -----------------------------------------------------
// FLSM
// -----------------------------------------------------

string FLSM(string ip, int oldPrefix, int requiredSubnets)
{
    stringstream out;

    // Find number of bits to borrow
    int borrowedBits = 0;

    while ((1 << borrowedBits) < requiredSubnets)
    {
        borrowedBits++;
    }

    // New prefix
    int newPrefix = oldPrefix + borrowedBits;

    if (newPrefix > 30)
    {
        return "ERROR: Cannot create these many subnets.\n";
    }

    // Remaining host bits
    int hostBits = 32 - newPrefix;

    // Total addresses per subnet
    uint32_t addresses = 1 << hostBits;

    // Usable hosts
    uint32_t usableHosts = addresses - 2;

    // Starting network
    uint32_t network = ipToInt(ip);

    out << "\n========================================\n";
    out << "        FIXED SIZE SUBNETTING\n";
    out << "========================================\n";

    out << "Original Prefix : /" << oldPrefix << "\n";
    out << "Borrowed Bits   : " << borrowedBits << "\n";
    out << "New Prefix      : /" << newPrefix << "\n";
    out << "Subnet Mask     : " << getMask(newPrefix) << "\n";
    out << "Total Addresses : " << addresses << "\n";
    out << "Usable Hosts    : " << usableHosts << "\n\n";

    for (int i = 0; i < requiredSubnets; i++)
    {
        uint32_t broadcast = network + addresses - 1;

        out << "------------- Subnet " << i + 1 << " -------------\n";

        out << "Subnet ID       : "
            << intToIp(network) << "/" << newPrefix << "\n";

        out << "Network IP      : "
            << intToIp(network) << "\n";

        out << "Subnet Mask     : "
            << getMask(newPrefix) << "\n";

        out << "Broadcast IP    : "
            << intToIp(broadcast) << "\n";

        if (usableHosts > 0)
        {
            out << "Usable IP Range : "
                << intToIp(network + 1)
                << " - "
                << intToIp(broadcast - 1)
                << "\n";
        }

        out << "\n";

        network = broadcast + 1;
    }

    return out.str();
}

// -----------------------------------------------------
// VLSM
// -----------------------------------------------------

struct Subnet
{
    int hosts;
    int originalNumber;
};

// Find smallest prefix that can support hosts
int findPrefix(int hosts)
{
    int hostBits = 0;

    while ((1 << hostBits) < hosts + 2)
    {
        hostBits++;
    }

    return 32 - hostBits;
}

string VLSM(
    string ip,
    int oldPrefix,
    vector<int> hostRequirements)
{
    stringstream out;

    vector<Subnet> subnets;

    for (int i = 0; i < hostRequirements.size(); i++)
    {
        subnets.push_back({
            hostRequirements[i],
            i + 1
        });
    }

    // Largest subnet first
    sort(subnets.begin(), subnets.end(),
         [](Subnet a, Subnet b)
         {
             return a.hosts > b.hosts;
         });

    uint32_t network = ipToInt(ip);

    out << "\n========================================\n";
    out << "       VARIABLE SIZE SUBNETTING\n";
    out << "========================================\n";

    out << "Original Prefix : /"
        << oldPrefix << "\n\n";

    for (auto s : subnets)
    {
        int prefix = findPrefix(s.hosts);

        if (prefix < oldPrefix)
        {
            return "ERROR: Network does not have enough address space.\n";
        }

        int hostBits = 32 - prefix;

        uint32_t addresses = 1 << hostBits;

        uint32_t broadcast =
            network + addresses - 1;

        out << "------------- Subnet "
            << s.originalNumber
            << " -------------\n";

        out << "Required Hosts  : "
            << s.hosts << "\n";

        out << "Subnet ID       : "
            << intToIp(network)
            << "/" << prefix << "\n";

        out << "Network IP      : "
            << intToIp(network) << "\n";

        out << "Subnet Mask     : "
            << getMask(prefix) << "\n";

        out << "Broadcast IP    : "
            << intToIp(broadcast) << "\n";

        out << "Usable IP Range : "
            << intToIp(network + 1)
            << " - "
            << intToIp(broadcast - 1)
            << "\n\n";

        network = broadcast + 1;
    }

    return out.str();
}

// -----------------------------------------------------
// SERVER
// -----------------------------------------------------

int main()
{
    int serverSocket, clientSocket;

    sockaddr_in serverAddr{}, clientAddr{};

    socklen_t clientSize =
        sizeof(clientAddr);

    // Create socket
    serverSocket =
        socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1)
    {
        cout << "Socket creation failed\n";
        return 1;
    }

    // Server configuration
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    // Bind
    if (bind(
            serverSocket,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr)) < 0)
    {
        cout << "Bind failed\n";
        return 1;
    }

    // Listen
    listen(serverSocket, 5);

    cout << "====================================\n";
    cout << "       SUBNETTING SERVER\n";
    cout << "====================================\n";

    cout << "Server listening on port "
         << PORT << "...\n";

    // Accept client
    clientSocket =
        accept(
            serverSocket,
            (sockaddr*)&clientAddr,
            &clientSize);

    if (clientSocket < 0)
    {
        cout << "Client connection failed\n";
        return 1;
    }

    cout << "Client connected.\n";

    // Receive request
    char buffer[4096];

    memset(buffer, 0, sizeof(buffer));

    recv(
        clientSocket,
        buffer,
        sizeof(buffer) - 1,
        0);

    string request(buffer);

    stringstream ss(request);

    int mode;
    string ip;
    int prefix;

    ss >> mode >> ip >> prefix;

    string result;

    // FLSM
    if (mode == 1)
    {
        int numberOfSubnets;

        ss >> numberOfSubnets;

        result =
            FLSM(
                ip,
                prefix,
                numberOfSubnets);
    }

    // VLSM
    else if (mode == 2)
    {
        int n;

        ss >> n;

        vector<int> hosts(n);

        for (int i = 0; i < n; i++)
        {
            ss >> hosts[i];
        }

        result =
            VLSM(
                ip,
                prefix,
                hosts);
    }

    else
    {
        result = "Invalid option\n";
    }

    // Display on server
    cout << "\n" << result;

    // Send to client
    send(
        clientSocket,
        result.c_str(),
        result.size(),
        0);

    close(clientSocket);
    close(serverSocket);

    return 0;
}