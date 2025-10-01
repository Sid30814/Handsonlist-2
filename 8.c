/*
============================================================================
Name : 8.c
Author : Siddhesh Sandeep Mahajan
Description : Write a separate program using signal system call to catch the following signals.
a. SIGSEGV
b. SIGINT
c. SIGFPE
d. SIGALRM (use alarm system call)
e. SIGALRM (use setitimer system call)
f. SIGVTALRM (use setitimer system call)
g. SIGPROF (use setitimer system call)
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>

void handler(int sig) {
    switch(sig) {
        case SIGSEGV:  printf("Caught SIGSEGV\n"); exit(1);
        case SIGINT:   printf("Caught SIGINT\n"); exit(0);
        case SIGFPE:   printf("Caught SIGFPE\n"); exit(1);
        case SIGALRM:  printf("Caught SIGALRM\n"); break;
        case SIGVTALRM: printf("Caught SIGVTALRM\n"); break;
        case SIGPROF:  printf("Caught SIGPROF\n"); break;
        default:       printf("Caught signal %d\n", sig);
    }
}

int main() {
    signal(SIGSEGV, handler);
    signal(SIGINT, handler);
    signal(SIGFPE, handler);
    signal(SIGALRM, handler);
    signal(SIGVTALRM, handler);
    signal(SIGPROF, handler);

    alarm(2);  // SIGALRM using alarm()

    struct itimerval it_real;
    it_real.it_interval.tv_sec = 0;
    it_real.it_interval.tv_usec = 0;
    it_real.it_value.tv_sec = 3; // SIGALRM using setitimer
    it_real.it_value.tv_usec = 0;
    setitimer(ITIMER_REAL, &it_real, NULL);

    struct itimerval it_vt;
    it_vt.it_interval.tv_sec = 1;
    it_vt.it_interval.tv_usec = 0;
    it_vt.it_value.tv_sec = 1; // SIGVTALRM
    it_vt.it_value.tv_usec = 0;
    setitimer(ITIMER_VIRTUAL, &it_vt, NULL);

    struct itimerval it_prof;
    it_prof.it_interval.tv_sec = 2;
    it_prof.it_interval.tv_usec = 0;
    it_prof.it_value.tv_sec = 2; // SIGPROF
    it_prof.it_value.tv_usec = 0;
    setitimer(ITIMER_PROF, &it_prof, NULL);

    while(1) pause(); // wait for signals

    return 0;
}
/*
output-----------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 8.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Caught SIGALRM
^CCaught SIGINT
*/
