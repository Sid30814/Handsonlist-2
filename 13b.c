/*
============================================================================
Name : 13b.c
Author : Siddhesh Sandeep Mahajan
Description : Write two programs: first program is waiting to catch SIGSTOP signal, the second program
will send the signal (using kill system call). Find out whether the first program is able to catch
the signal or not.
Date: 30 Sept 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <pid>\n", argv[0]);
        return 1;    }
    int pid = atoi(argv[1]);
 // send SIGSTOP
    if (kill(pid, SIGSTOP) == 0) {
        printf("Sent SIGSTOP to %d\n", pid);
    } else {
        perror("kill");
    }
    sleep(2);
    // resume process with SIGCONT
    if (kill(pid, SIGCONT) == 0) {
        printf("Sent SIGCONT to %d\n", pid); } else {
        perror("kill");    }

    return 0;
}
/*
output------------------------------------------------
terminal 1
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ gcc 13a.c -o 13recv
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./13recv
My PID is 11904
Waiting...
Waiting...
Waiting...
Waiting...
Waiting...
Waiting...
Waiting...

[1]+  Stopped                 ./13recv
terminal 2
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ gcc 13b.c -o 13send
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./13send 11904
Sent SIGSTOP to 11904
Sent SIGCONT to 11904
The first program cannot catch SIGSTOP.
*/

