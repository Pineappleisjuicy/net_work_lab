#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define SIZE 1024

int main()
{
    int sockfd, newsock;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);

    FILE *file;
    int bytes;

    char filename[SIZE];
    char message[SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd < 0)
    {
        perror("socker failed");
        exit(1);
    }

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    if(bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind failed");
        exit(1);
    }
    if(listen(sockfd, 3) < 0)
    {
        perror("listen failed");
        exit(1);
    }

    printf("server waiting for client\n");
    
    newsock = accept(sockfd, (struct sockaddr *)&address, &addrlen);
    if(newsock < 0)
    {
        perror("accept failed");
        exit(1);
    }

    printf("connected\n");

    memset(filename, 0, sizeof(filename));
    recv(newsock, filename, sizeof(filename), 0);
    printf("clinet requested the file %s",filename);

    file = fopen(filename, "r");

    if(file == NULL)
    {
        perror("file not found");
        strcpy(message, "file not found\n");
        send(newsock, message, strlen(message), 0);
        close(sockfd);
        close(newsock);
        return 0;
    }

    while((bytes = fread(message, 1, sizeof(message), file)) > 0)
    {
        send(newsock, message, bytes, 0);
    }
    printf("content sent\n");
    close(sockfd);
    close(newsock);
    fclose(file);
    return 0;
}