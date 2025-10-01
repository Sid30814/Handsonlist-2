/*
============================================================================
Name : 26.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to send messages to the message queue. Check $ipcs -q
Date: 1 Oct 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msgbuf {
    long mtype;      // msg type (>0)
    char mtext[100]; // msg text
};
int main() {
    key_t key = ftok(".", 'A'); // generate key
    if (key == -1) { perror("ftok"); exit(1); }
    int msgid = msgget(key, 0666 | IPC_CREAT); // create or get queue
    if (msgid == -1) { perror("msgget"); exit(1); }

     struct msgbuf msg;
     msg.mtype = 1;                     // message type
    strcpy(msg.mtext, "Hello Message"); // message content
    if (msgsnd(msgid, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        exit(1);  }

    printf("Message sent successfully. Message Queue ID: %d\n", msgid);
    return 0;
}
/*output
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 26.c 
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Message sent successfully. Message Queue ID: 0
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0x41063725 0          siddhesh-m 666        100          1           

*/
