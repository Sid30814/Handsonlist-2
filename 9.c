/*
============================================================================
Name : 9.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT
signal - Use signal system call.
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    
    signal(SIGINT, SIG_IGN);
    printf("SIGINT is ignored. you can try  Ctrl+C...\n");
    sleep(5);  
    signal(SIGINT, SIG_DFL);
    printf("SIGINT is now back to default. Press Ctrl+C to terminate the program.\n");

        while(1) {
        sleep(1);
    }

    return 0;
}
/*
output ------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 9.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
SIGINT is ignored. you can try  Ctrl+C...
^C^C^CSIGINT is now back to default. Press Ctrl+C to terminate the program.
^C
*/
