/*
============================================================================
Name : 12.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to create an orphan process. Use kill system call to send SIGKILL signal to the parent process from the child process.
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

int main() {
    pid_t pid = fork();

    if(pid < 0) {
        perror("fork error");
        exit(1);
    }

    if(pid > 0) {
        // Parent process
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);
        while(1) {
            printf("Parent running.\n");
            sleep(2);
        }
    } else {
        // Child process
        sleep(3); // Give parent some time to run
        printf("Child killing parent PID: %d\n", getppid());
        kill(getppid(), SIGKILL); // Kill the parent
        printf("Child continues running as orphan. PID: %d, Parent PID: %d\n", getpid(), getppid());

        while(1) {
            sleep(2);
        }
    }

    return 0;
}
/*
output----------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 12.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Parent PID: 10572, Child PID: 10573
Parent running.
Parent running.
Child killing parent PID: 10572
Child continues running as orphan. PID: 10573, Parent PID: 10572
Killed
*/
