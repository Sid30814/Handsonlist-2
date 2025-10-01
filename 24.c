/*
============================================================================
Name : 24.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to create a message queue and print the key and message queue id.
Date: 1 Oct 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    // Generate a key
    key_t key = ftok(".", 'A'); // '.' = current directory, 'A' = project identifier
    if (key == -1) {
        perror("ftok");
        exit(1);
    }
 // Creating message queue
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {        perror("msgget");
        exit(1);
    }
printf("Message Queue Key: %d\n", key);
    printf("Message Queue ID: %d\n", msgid);

    return 0;
}
/*
 output------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 24.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Message Queue Key: 1090926373
Message Queue ID: 0
*/
