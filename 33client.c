/*
============================================================================
Name : 33client.c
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
    int sockfd;
    struct sockaddr_in serv_addr;
    char buf[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) { perror("socket"); exit(1); }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);
    inet_pton(AF_INET, "SERVER_IP_HERE", &serv_addr.sin_addr); // replace with server IP

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect"); exit(1);
    }

    char msg[] = "Hello from client";
    write(sockfd, msg, strlen(msg)+1);
    read(sockfd, buf, sizeof(buf));
    printf("Received from server: %s\n", buf);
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

