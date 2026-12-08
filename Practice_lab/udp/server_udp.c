#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main (){

    int sockfd;
    char buffer[1024];

    struct sockaddr_in server_addr, client_addr;
    socklen_t len = sizeof(client_addr);

    // Create socket
    sockfd = socket(AF_INET,SOCK_DGRAM,0);
    if(sockfd < 0){
        perror("Socket failed to create");
        return 1;
    }

    printf("Socket created\n");

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if(bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0){
        perror("Bind failed");
        close(sockfd);
        return 1;
    }
    printf("Waiting for incoming messages...\n");

    // Receive message from client
    int n = recvfrom(sockfd, buffer, sizeof(buffer)-1, 0, (struct sockaddr*)&client_addr, &len);
    if(n < 0){
        perror("Receive failed");
        close(sockfd);
        return 1;
    }
    buffer[n] = '\0';
    printf("Message received from client: %s\n", buffer);

    // Send response to client
    char response[] = "Hello Client";
    sendto(sockfd, response, sizeof(response), 0, (struct sockaddr*)&client_addr, len);
    printf("Response sent to client: %s\n", response);


    // Close socket
    close(sockfd);
    return 0;

}
