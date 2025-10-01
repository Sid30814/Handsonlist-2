/*
============================================================================
Name : 25.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to print a message queue's (use msqid_ds and ipc_perm structures)
a. access permission
b. uid, gid
c. time of last message sent and received
d. time of last change in the message queue
d. size of the queue
f. number of messages in the queue
g. maximum number of bytes allowed
h. pid of the msgsnd and msgrcv
Date: 1 Oct 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

int main() {
    key_t key = ftok(".", 'A'); // same key as used to create the queue
    if (key == -1) { perror("ftok"); exit(1); }

    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) { perror("msgget"); exit(1); }
    struct msqid_ds info;
    if (msgctl(msgid, IPC_STAT, &info) == -1) {
        perror("msgctl");
        exit(1);
    }    printf("Access permissions: %o\n", info.msg_perm.mode & 0777);
    printf("Owner UID: %d\n", info.msg_perm.uid);
    printf("Owner GID: %d\n", info.msg_perm.gid);
    printf("Time last message sent: %s", ctime(&info.msg_stime));
    printf("Time last message received: %s", ctime(&info.msg_rtime));
    printf("Time of last change: %s", ctime(&info.msg_ctime));
    printf("Current number of bytes in queue: %ld\n", info.__msg_cbytes);
    printf("Number of messages in queue: %ld\n", info.msg_qnum);
    printf("Maximum bytes allowed in queue: %ld\n", info.msg_qbytes);
    printf("PID of last msgsnd: %d\n", info.msg_lspid);
    printf("PID of last msgrcv: %d\n", info.msg_lrpid);
    return 0;
}
/*
output----------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 25.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Access permissions: 666
Owner UID: 1000
Owner GID: 1000
Time last message sent: Thu Jan  1 05:30:00 1970
Time last message received: Thu Jan  1 05:30:00 1970
Time of last change: Wed Oct  1 16:43:53 2025
Current number of bytes in queue: 0
Number of messages in queue: 0
Maximum bytes allowed in queue: 16384
PID of last msgsnd: 0
PID of last msgrcv: 0
*/
