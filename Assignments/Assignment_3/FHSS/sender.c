#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>



// int frequencies[8] = {200, 300, 400, 500, 600, 700, 800, 900};
// int hop = 0;

// for (int i = 0; i < len; i += 3)
// {
//     struct Packet p;

//     p.seq = seq++;
//     p.freq = frequencies[hop];

//     hop = (hop + 1) % 8;

//     for (int j = 0; j < 3; j++)
//     {
//         if (i + j < len)
//             p.data[j] = message[i + j];
//         else
//             p.data[j] = '0';
//     }

//     p.data[3] = '\0';
// }
#define PORT 8080

struct Packet
{
    int seq;
    int freq;
    char data[4];
};

int frequencies[8] = {200,300,400,500,600,700,800,900};

int main()
{
    int sockfd;
    struct sockaddr_in serverAddr;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    char message[100];

    printf("Enter Binary Data : ");
    scanf("%s", message);

    int len = strlen(message);

    int seq = 1;
    int hop = 0;

    for(int i=0;i<len;i+=3)
    {
        struct Packet p;

        p.seq = seq++;
        p.freq = frequencies[hop];

        hop = (hop + 1) % 8;

        int j;

        for(j=0;j<3;j++)
        {
            if(i+j<len)
                p.data[j]=message[i+j];
            else
                p.data[j]='0';
        }

        p.data[3]='\0';

        sendto(sockfd,
               &p,
               sizeof(p),
               0,
               (struct sockaddr*)&serverAddr,
               sizeof(serverAddr));

        printf("Sent Packet\n");
        printf("Seq  : %d\n",p.seq);
        printf("Freq : %d Hz\n",p.freq);
        printf("Data : %s\n\n",p.data);

        sleep(1);
    }

    close(sockfd);

    return 0;
}
