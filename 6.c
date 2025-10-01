/*
============================================================================
Name : 6.c
Author : Siddhesh Sandeep Mahajan
Description : Write a simple program to create three threads.
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <pthread.h>


void* myThread(void* arg) {
    int id = *(int*)arg;
    printf("This is thread no %d\n", id);
    return NULL;
}

int main() {
    pthread_t threads[3];
    int thread_id[3];

    for (int i = 0; i < 3; i++) {
        thread_id[i] = i + 1; 
        pthread_create(&threads[i], NULL, myThread, &thread_id[i]);
    }

        for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Threads over.\n");
    return 0;
}
/*--------------------------------------------------------------
output
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 6.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
This is thread no 1
This is thread no 2
This is thread no 3
Threads over.
*/
