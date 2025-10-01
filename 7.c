/*
============================================================================
Name : 7.c
Author : Siddhesh Sandeep Mahajan
Description : Write a simple program to print the created thread ids.
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <pthread.h>


void* myThread(void* arg) {
    printf("This is thread id : %lu\n", pthread_self());
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    
    pthread_create(&t1, NULL, myThread, NULL);
    pthread_create(&t2, NULL, myThread, NULL);
    pthread_create(&t3, NULL, myThread, NULL);

  
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("All threads finished.\n");
    return 0;
}
/*output------------------------------------------------------------
 siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 7.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
This is thread id : 128527085074112
This is thread id : 128527076681408
This is thread id : 128527068288704
All threads finished.

 */
