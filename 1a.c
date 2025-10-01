/*
============================================================================
Name : 1a.c
Author : Siddhesh Sandeep Mahajan
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and
10micro second
a. ITIMER_REAL
b. ITIMER_VIRTUAL
c. ITIMER_PROF
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <signal.h>

void handler(int sig) {
    printf("ITIMER_REAL is expired!\n");
}

int main() {
    signal(SIGALRM, handler);
    struct itimerval timer;
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 10;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 10;
 setitimer(ITIMER_REAL, &timer, NULL);

    while(1); // wait for timer
}
/*output-----------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 1a.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
ITIMER_REAL is expired!
ITIMER_REAL is expired!
ITIMER_REAL is expired!*/
