/*
============================================================================
Name : 32b.c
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
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
union semun { int val; };

void sem_wait(int semid) { struct sembuf op = {0, -1, 0}; semop(semid, &op, 1); }
void sem_signal(int semid) { struct sembuf op = {0, 1, 0}; semop(semid, &op, 1); }

int main() {
    key_t key = ftok(".", 'E');
    int shmid = shmget(key, 100, 0666 | IPC_CREAT);
    char *shm = (char*) shmat(shmid, NULL, 0);

    int semid = semget(key, 1, 0666 | IPC_CREAT);
    union semun u; u.val = 1;
    semctl(semid, 0, SETVAL, u);

    if (fork() == 0) { // child
        sem_wait(semid);
        strcpy(shm, "Child writes here");
        printf("Child has written to shared memory\n");
        sem_signal(semid);
        exit(0);
    }

    sem_wait(semid);
    strcpy(shm, "Parent writes here");
    printf("Parent wrote to shared memory\n");
    sem_signal(semid);

    wait(NULL);

    printf("Final shared memory content: %s\n", shm);

    shmdt(shm);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID);

    return 0;
}
/*
output-----------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 32b.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Parent wrote to shared memory
Child has written to shared memory
Final shared memory content: Child writes here
*/

