/*
============================================================================
Name : 27.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to receive messages from the message queue.
a. with 0 as a flag
b. with IPC_NOWAIT as a flag
Date: 1 Oct 2025
============================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/ipc.h>
#include<sys/msg.h>

struct msgbuf{
long mtype;
char mtext[100];
};

int main(){

    key_t key = ftok(".",'A');
    if(key == -1){ perror("ftok"); exit(1); }
    int msgid = msgget(key,0666 | IPC_CREAT);
    if(msgid == -1){ perror("msgget"); exit(1); }

    struct msgbuf msg;
    // receive with 0 flag (blocking)
    if(msgrcv(msgid,&msg,sizeof(msg.mtext),1,0) != -1){
       printf("Received with 0 flag: %s\n",msg.mtext);
    } else { perror("msgrcv"); }

    // receive with IPC_NOWAIT (non-blocking)
    if(msgrcv(msgid,&msg,sizeof(msg.mtext),1,IPC_NOWAIT) != -1){
        printf("Received with IPC_NOWAIT: %s\n",msg.mtext);
    } else { perror("msgrcv non-blocking"); }

    return 0;
}
/*
output-------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 27.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Received with 0 flag: Hello Message    ------ > from previous program 
msgrcv non-blocking: No message of desired type
*/
