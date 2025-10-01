/*
============================================================================
Name : 32a.c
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
#include <sys/sem.h>
#include <unistd.h>
#include <sys/wait.h>

union semun {
    int val;
};

void sem_wait(int semid) {
    struct sembuf op = {0, -1, 0};
    semop(semid, &op, 1);
}

void sem_signal(int semid) {
    struct sembuf op = {0, 1, 0};
    semop(semid, &op, 1);
}

int main() {
    key_t key = ftok(".", 'D');
    int semid = semget(key, 1, 0666 | IPC_CREAT);
    union semun u; u.val = 1;
    semctl(semid, 0, SETVAL, u);

    int ticket = 0;

    if (fork() == 0) { // child
        for (int i = 0; i < 5; i++) {
            sem_wait(semid);
            ticket++;
            printf("Child issued ticket: %d\n", ticket);
	    sem_signal(semid);
            sleep(1);        }
        exit(0);
    }

    for (int i = 0; i < 5; i++) { // parent
        sem_wait(semid);
        ticket++;
        printf("Parent issued ticket: %d\n", ticket);
        sem_signal(semid);
        sleep(1); }

    wait(NULL);
    semctl(semid, 0, IPC_RMID); // remove semaphore
    return 0;
}
/*
output-----------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 32a.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Parent issued ticket: 1
Child issued ticket: 1
Child issued ticket: 2
Parent issued ticket: 2
Child issued ticket: 3
Parent issued ticket: 3
Child issued ticket: 4
Parent issued ticket: 4
Parent issued ticket: 5
Child issued ticket: 5
*/
