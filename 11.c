/*
============================================================================
Name : 11.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal -
use sigaction system call.
Date: 30 Sept 2025
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    struct sigaction sa;

    // Ignore SIGINT
    sa.sa_handler = SIG_IGN;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);

    printf("SIGINT is ignored. Press C if you want to check\n");
    sleep(5); // Wait 5 seconds

    // Reset SIGINT to default
    sa.sa_handler = SIG_DFL;
    sigaction(SIGINT, &sa, NULL);

    printf("SIGINT is now back to default. Press Ctrl+C to terminate the program.\n");

    // Keep program running to test
    while(1) {
        sleep(1);
    }

    return 0;
}
/*
output------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 11.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
SIGINT is ignored. Press C if you want to check
^C^CSIGINT is now back to default. Press Ctrl+C to terminate the program.
^C
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ */
