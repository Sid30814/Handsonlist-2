/*
============================================================================
Name : 31a.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to create a semaphore and initialize value to the semaphore.
a. create a binary semaphore
b. create a counting semaphore
Date: 1 Oct 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>

int main() {
    key_t key = ftok(".", 'B');  // generate key
    if (key == -1) { perror("ftok"); exit(1); }
   int semid = semget(key, 1, 0666 | IPC_CREAT); // 1 semaphore
    if (semid == -1) { perror("semget"); exit(1); }
    // initialize to 1 (binary semaphore)
    if (semctl(semid, 0, SETVAL, 1) == -1) { perror("semctl"); exit(1); }
    printf("Binary semaphore is created and in its set to 1. Semaphore ID: %d\n", semid);
    return 0;
}
/*output------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 31a.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Binary semaphore is created and in its set to 1. Semaphore ID: 0
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ipcs -s

------ Semaphore Arrays --------
key        semid      owner      perms      nsems
0x42063725 0          siddhesh-m 666        1
0x43063725 1          siddhesh-m 666        1
*/
