/*
============================================================================
Name : 32c.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to implement semaphore to protect any critical section.
a. rewrite the ticket number creation program using semaphore
b. protect shared memory from concurrent write access
c. protect multiple pseudo resources ( may be two) using counting semaphore
d. remove the created semaphore
Date: 1 Oct 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/sem.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/wait.h>

union semun { int val; };
void sem_wait(int semid, int num) { struct sembuf op = {num, -1, 0}; semop(semid, &op, 1); }
void sem_signal(int semid, int num) { struct sembuf op = {num, 1, 0}; semop(semid, &op, 1); }

int main() {
    key_t key = ftok(".", 'F');
    int semid = semget(key, 2, 0666 | IPC_CREAT); // 2 resources
    union semun u; u.val = 1; // each resource available once
    semctl(semid, 0, SETVAL, u);
    semctl(semid, 1, SETVAL, u);

    if (fork() == 0) { // child
        sem_wait(semid, 0);
        printf("Child using resource 0\n");
        sleep(1);
        sem_signal(semid, 0);
        exit(0);
    }

    sem_wait(semid, 1);
    printf("Parent using resource 1\n");
    sleep(1);
    sem_signal(semid, 1);

    wait(NULL);
    semctl(semid, 0, IPC_RMID); // remove semaphore
    return 0;
}
/*output---------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 32c.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Parent using resource 1
Child using resource 0
*/
