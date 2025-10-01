/*
============================================================================
Name : 10c.c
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

void handler(int sig) {
    printf("Caught SIGFPE\n");
    fflush(stdout);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGFPE, &sa, NULL);

    char c;
    while(1) {
        printf("Press f to trigger SIGFPE, q to quit: ");
        fflush(stdout);
        c = getchar(); getchar(); // consume newline
        if(c == 'f') raise(SIGFPE); // trigger safely
        else if(c == 'q') break;
    }
    return 0;
}
/*output---------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 10c.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Press f to trigger SIGFPE, q to quit: f
Caught SIGFPE
Press f to trigger SIGFPE, q to quit: f
Caught SIGFPE
Press f to trigger SIGFPE, q to quit: q
*/
