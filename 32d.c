/*
============================================================================
Name : 32d.c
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

int main() {
    key_t key = ftok(".", 'B');  // same key as used before
    if (key == -1) { perror("ftok"); exit(1); }

    int semid = semget(key, 1, 0666); // get existing semaphore
    if (semid == -1) { perror("semget"); exit(1); }
    if (semctl(semid, 0, IPC_RMID) == -1) { // remove semaphore
        perror("semctl IPC_RMID");
        exit(1);
    }    printf("Semaphore removed successfully. ID: %d\n", semid);
    return 0;
}
/*
 * output--------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 32d.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Semaphore removed successfully. ID: 0
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ipcs -s

------ Semaphore Arrays --------
key        semid      owner      perms      nsems     
0x43063725 1          siddhesh-m 666        1         

*/
