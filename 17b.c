/*
============================================================================
Name : 17b.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to execute ls -l | wc.
a. use dup
b. use dup2
c. use fcntl
Date: 1st Oct 2025
============================================================================
*/

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) { // child: ls -l
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO); //  stdout to pipe
        execlp("ls", "ls", "-l", NULL);
        perror("execlp failed");
        exit(1);
    } else { // parent: wc
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);  //  stdin to pipe
        execlp("wc", "wc", NULL);
        perror("execlp failed");
        exit(1);
    }
}
/*
output-----------------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 17b.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
     27     236    1880*/
