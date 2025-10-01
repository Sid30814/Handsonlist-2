/*
============================================================================
Name : 33server.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to communicate between two machines using socket.
Date: 1 Oct 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    char buf[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) { perror("socket"); exit(1); }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY; // bind to all interfaces
    serv_addr.sin_port = htons(5000);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind"); exit(1);
    }
    listen(sockfd, 5);
    printf("Server listening on port 5000...\n");
    newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
    if (newsockfd < 0) { perror("accept"); exit(1); }
    read(newsockfd, buf, sizeof(buf));
    printf("Received from client: %s\n", buf);
    char msg[] = "Hello from server";
    write(newsockfd, msg, strlen(msg)+1);
    close(newsockfd);
    close(sockfd);

    return 0;
}
/*output------------------------------------
teminal 1
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 33server.c -o 33server
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./33server
Server listening on port 5000...
Received from client: Hello from client
terminal 2
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 33client.c -o 33client
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./33client
Received from server: Hello from server

*/
