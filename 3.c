/*
============================================================================
Name : 3.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to set (any one) system resource limit. Use setrlimit system call.
Date: 30 Sept 2025
============================================================================
*/
#include <stdio.h>
#include <sys/resource.h>
#include <stdlib.h>

int main() {
    struct rlimit limit;

    // First, get the current limit
    if (getrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("getrlimit");
        exit(1);
    }

    printf("Before change:\n");
    printf("  Soft limit: %ld\n", (long)limit.rlim_cur);
    printf("  Hard limit: %ld\n\n", (long)limit.rlim_max);

    // Change the soft limit (e.g., reduce to 512 files)
    limit.rlim_cur = 512;

    if (setrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("setrlimit");
        exit(1);
    }

    // Check again after setting
    if (getrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("getrlimit");
        exit(1);
    }

    printf("After change:\n");
    printf("  Soft limit: %ld\n", (long)limit.rlim_cur);
    printf("  Hard limit: %ld\n", (long)limit.rlim_max);

    return 0;
}
/*------------------------------------------------
 output
 siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 3.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Before change:
  Soft limit: 1024
  Hard limit: 1048576

After change:
  Soft limit: 512
  Hard limit: 1048576

 */
