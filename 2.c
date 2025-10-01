/*
============================================================================
Name : 2.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to print the system resource limits. Use getrlimit system call.
Date: 30 Sept 2025
============================================================================
*/
#include <stdio.h>
#include <sys/resource.h>
#include <stdlib.h>

void print_limit(int resource, const char *name) {
    struct rlimit limit;

    if (getrlimit(resource, &limit) == 0) {
        printf("%s:\n", name);

        if (limit.rlim_cur == RLIM_INFINITY)
            printf("  Soft limit is unlimited\n");
        else
            printf("  Soft limit is  %ld\n", (long)limit.rlim_cur);

        if (limit.rlim_max == RLIM_INFINITY)
            printf("  Hard limit is  unlimited\n\n");
        else
            printf("  Hard limit is %ld\n\n", (long)limit.rlim_max);
    } else {
        perror("getrlimit");
    }
}

int main() {
    printf("=== System Resource Limits ===\n\n");

    print_limit(RLIMIT_CPU, "CPU time (seconds)");
    print_limit(RLIMIT_FSIZE, "File size (bytes)");
    print_limit(RLIMIT_DATA, "Data segment size (bytes)");
    print_limit(RLIMIT_STACK, "Stack size (bytes)");
    print_limit(RLIMIT_CORE, "Core file size (bytes)");
    print_limit(RLIMIT_NOFILE, "Open files");

    return 0;
}
/*--------------------------------------------------------
output
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 2.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
=== System Resource Limits ===

CPU time (seconds):
  Soft limit is unlimited
  Hard limit is  unlimited

File size (bytes):
  Soft limit is unlimited
  Hard limit is  unlimited

Data segment size (bytes):
  Soft limit is unlimited
  Hard limit is  unlimited

Stack size (bytes):
  Soft limit is  8388608
  Hard limit is  unlimited

Core file size (bytes):
  Soft limit is  0
  Hard limit is  unlimited

Open files:
  Soft limit is  1024
  Hard limit is 1048576
*/
