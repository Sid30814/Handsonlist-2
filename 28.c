/*
============================================================================
Name : 28.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to change the exiting message queue permission. (use msqid_ds structure).
Date: 1 Oct 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key = ftok(".", 'A');           // generate key
    if (key == -1) { perror("ftok"); exit(1); }

    int msgid = msgget(key, 0666);        // get the existing queue
    if (msgid == -1) { perror("msgget"); exit(1); }

    struct msqid_ds info;

    if (msgctl(msgid, IPC_STAT, &info) == -1) { // get current info
        perror("msgctl IPC_STAT");
        exit(1);
    }
    info.msg_perm.mode = 0644;             // change permission
    if (msgctl(msgid, IPC_SET, &info) == -1) { // set new permission
        perror("msgctl IPC_SET");
        exit(1);    }
    printf("Message queue permissions has changed to 0644\n");
    return 0;
}
/*
output------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 28.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Message queue permissions has changed to 0644
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0x41063725 0          siddhesh-m 644        0            0           

*/
