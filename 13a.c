/*
============================================================================
Name : 13a.c
Author : Siddhesh Sandeep Mahajan
Description : Write two programs: first program is waiting to catch SIGSTOP signal, the second program
will send the signal (using kill system call). Find out whether the first program is able to catch
the signal or not.
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
void handler(int sig) {
    printf("Caught signal %d\n", sig);
}

int main() {
    printf("My PID is %d\n", getpid());
    // trying to catch SIGSTOP (this wont work)
    signal(SIGSTOP, handler);
    signal(SIGTERM, handler); // SIGTERM will work, for comparison
    while(1) {
        printf("Waiting...\n");
        sleep(3); }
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
