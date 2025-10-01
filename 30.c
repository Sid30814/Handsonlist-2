/*
============================================================================
Name : 30.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to create a shared memory.
a. write some data to the shared memory
b. attach with O_RDONLY and check whether you are able to overwrite.
c. detach the shared memory
d. remove the shared memory
Date: 1 Oct 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

int main() {
    key_t key = ftok(".", 'A');             // generate key
    if (key == -1) { perror("ftok"); exit(1); }
 int shmid = shmget(key, 1024, 0666 | IPC_CREAT); // create shared memory
    if (shmid == -1) { perror("shmget"); exit(1); }
  char *shmaddr = (char *) shmat(shmid, NULL, 0);  // attach read/write
    if (shmaddr == (char *) -1) { perror("shmat"); exit(1); }
 strcpy(shmaddr, "Hello Shared Memory");          // write data
    printf("Data is  written: %s\n", shmaddr);
 // attach read-only
    char *shmaddr_ro = (char *) shmat(shmid, NULL, SHM_RDONLY);
    if (shmaddr_ro == (char *) -1) { perror("shmat RO"); exit(1); }
    printf("Read-only attached data: %s\n", shmaddr_ro);

    shmdt(shmaddr);      // detach read/write
    shmdt(shmaddr_ro);   // detach read-only

    // remove shared memory
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl IPC_RMID");
        exit(1); }
   printf("Shared memory removed successfully\n");
    return 0;
}
/*
 * output----------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 30.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Data is  written: Hello Shared Memory
Read-only attached data: Hello Shared Memory
Shared memory removed successfully
*/
