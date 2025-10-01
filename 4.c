/*
============================================================================
Name : 4.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to measure how much time is taken to execute 100 getppid ( )
system call. Use time stamp counter.
Date: 30 Sept 2025
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <time.h>

int main() {
    struct timespec start, end;
    long long elapsed_ns;
    int i;

    
    clock_gettime(CLOCK_MONOTONIC, &start);

    
    for (i = 0; i < 100; i++) {
        getppid();
    }

  
    clock_gettime(CLOCK_MONOTONIC, &end);

   
    elapsed_ns = (end.tv_sec - start.tv_sec) * 1000000000LL +
                 (end.tv_nsec - start.tv_nsec);

    printf("Total time for 100 getppid() calls: %lld ns\n", elapsed_ns);
    printf("Average time per call: %lld ns\n", elapsed_ns / 100);

    return 0;
}
/*
output-------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 4.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Total time for 100 getppid() calls: 38923 ns
Average time per call: 389 ns

*/
