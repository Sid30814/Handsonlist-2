/*
============================================================================
Name : 10b.c
Author : Siddhesh Sandeep Mahajan
Description : Write a separate program using sigaction system call to catch the following signals.
a. SIGSEGV
b. SIGINTc. SIGFPE
Date: 30 Sept 2025
============================================================================
*/


#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGINT\n");
    exit(0);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGINT, &sa, NULL);

    printf("Press Ctrl+C to trigger SIGINT\n");

    while(1) {
        sleep(1);
    }

    return 0;

}
/*
output------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 10b.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Press Ctrl+C to trigger SIGINT
^CCaught SIGINT
*/
