#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SIZE 1024
#define PORT 8080

int main()
{
    int sockfd;
    struct sockaddr_in address;
    char filename[SIZE];
    char message[SIZE];
    int bytes;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0)
    {
        perror("socker error");
        exit(1);
    }
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    
    if(inet_pton(AF_INET, "127.0.0.1", &address.sin_addr) <= 0)
    {
        perror("invalid address");
        exit(1);
    }

    if(connect(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("connection failed");
        exit(1);
    }
    printf("connection established\n");

    printf("enter the filename: ");
    scanf("%s",filename);
    send(sockfd, filename, strlen(filename)+1, 0);

    printf("file content: ");

    while((bytes = recv(sockfd, message, sizeof(message), 0)) > 0)
    {
        fwrite(message, 1, bytes, stdout);
    }
    close(sockfd);
    return 0;
}