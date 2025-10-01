/*
============================================================================
Name : 34b.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to create a concurrent server.
a. use fork
b. use pthread_create
Date: 1 Oct 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

void* handle_client(void* arg) {
    int client_sock = *(int*)arg;
    free(arg);

    char buf[100];
    read(client_sock, buf, sizeof(buf));
    printf("Received: %s\n", buf);

    char msg[] = "Hello from server but 34b";
    write(client_sock, msg, strlen(msg)+1);

    close(client_sock);
    return NULL;
}

int main() {
    int sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen = sizeof(cli_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) { perror("socket"); exit(1); }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind"); exit(1);
    }

    listen(sockfd, 5);
    printf("Server listening on port 5000...\n");

    while(1) {
        int* client_sock = malloc(sizeof(int));
        *client_sock = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
        if (*client_sock < 0) { perror("accept"); free(client_sock); continue; }

        pthread_t tid;
        pthread_create(&tid, NULL, handle_client, client_sock);
        pthread_detach(tid); // automatically reclaim thread resources
    }

    close(sockfd);
    return 0;
}
/*
 * output------------------------------------
terminal 1
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 34b.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Server listening on port 5000...
Received: Hello from client

terminal 2
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 33client.c -o 33client
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./33client
Received from server: Hello from server but 34b

*/
