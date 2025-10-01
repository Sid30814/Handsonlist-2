/*
============================================================================
Name : 5.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to print the system limitation of
a. maximum length of the arguments to the exec family of functions.
b. maximum number of simultaneous process per user id.
c. number of clock ticks (jiffy) per second.
d. maximum number of open files
e. size of a page
f. total number of pages in the physical memory
g. number of currently available pages in the physical memory.
Date: 30 Sept 2025
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/resource.h>

int main() {
    struct rlimit l;
    long a, b, c, d, e, f, g;

    // a. Maximum length of arguments to exec functions
    a = sysconf(_SC_ARG_MAX);
    printf("a. Max args to exec: %ld bytes\n", a);

    // b. Max simultaneous processes per user
    if (getrlimit(RLIMIT_NPROC, &l) == 0)
        printf("b. Max processes: soft=%ld hard=%ld\n", (long)l.rlim_cur, (long)l.rlim_max);

    // c. Number of clock ticks per second
    c = sysconf(_SC_CLK_TCK);
    printf("c. Clock ticks/sec: %ld\n", c);

    // d. Max number of open files
    if (getrlimit(RLIMIT_NOFILE, &l) == 0)
        printf("d. Max open files: soft=%ld hard=%ld\n", (long)l.rlim_cur, (long)l.rlim_max);

    // e. Size of a page
    e = sysconf(_SC_PAGESIZE);
    printf("e. Page size: %ld bytes\n", e);

    // f. Total number of pages in physical memory
    f = sysconf(_SC_PHYS_PAGES);
    printf("f. Total pages: %ld\n", f);

    // g. Number of currently available pages
    g = sysconf(_SC_AVPHYS_PAGES);
    printf("g. Available pages: %ld\n", g);

    return 0;
}
/*-------------------------------------------------------------
 output
 siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 5.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
a. Max args to exec: 2097152 bytes
b. Max processes: soft=61881 hard=61881
c. Clock ticks/sec: 100
d. Max open files: soft=1024 hard=1048576
e. Page size: 4096 bytes
f. Total pages: 3998320
g. Available pages: 2462364
 */
