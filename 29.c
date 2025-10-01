/*
============================================================================
Name : 29.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to remove the message queue.
Date: 1 Oct 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
int main(){
	key_t key =ftok(".",'A');
	if(key==-1){perror("ftok"); exit(1);}
	int msgid = msgget(key,0666);
	if(msgid ==-1) { perror("msgget"); exit(1);}
	if (msgctl(msgid, IPC_RMID, NULL) == -1) { // remove queue
        perror("msgctl IPC_RMID");
        exit(1);
    } printf("Message queue is  removed \n");
    return 0;
}
/*
output-----------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 29.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Message queue is  removed
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages


*/
