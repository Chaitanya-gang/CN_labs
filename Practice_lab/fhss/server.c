#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct Packet
{
    int seq;
    int freq;
    char data[4];
};

int main()
{
    int sockfd;

    struct sockaddr_in serverAddr,clientAddr;

    sockfd = socket(AF_INET,SOCK_DGRAM,0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd,(struct sockaddr*)&serverAddr,sizeof(serverAddr));

    socklen_t len = sizeof(clientAddr);

    struct Packet p;

    char reconstructed[500]="";

    printf("Waiting for packets...\n\n");

    while(1)
    {
        int n = recvfrom(sockfd,
                         &p,
                         sizeof(p),
                         0,
                         (struct sockaddr*)&clientAddr,
                         &len);

        if(n<=0)
            break;

        printf("Packet Received\n");
        printf("Seq  : %d\n",p.seq);
        printf("Freq : %d Hz\n",p.freq);
        printf("Data : %s\n\n",p.data);

        strcat(reconstructed,p.data);
    }

    printf("Reconstructed Binary = %s\n",reconstructed);

    close(sockfd);

    return 0;
}
