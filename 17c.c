/*
============================================================================
Name : 17c.c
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
#include <fcntl.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) { // child: run ls -l
        close(fd[0]);                 // close unused read end
        close(STDOUT_FILENO);         // close stdout (fd = 1)
        fcntl(fd[1], F_DUPFD, STDOUT_FILENO); // duplicate fd[1] to  1
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls failed");
        exit(1);
    } else { // parent: run wc
        close(fd[1]);                 // close unused write end
        close(STDIN_FILENO);          // close stdin (fd = 0)
        fcntl(fd[0], F_DUPFD, STDIN_FILENO);  // duplicate fd[0] to  0
        execlp("wc", "wc", NULL);
        perror("execlp wc failed");
        exit(1);
    }
}
/*
output-------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 17c.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
     28     245    1952
*/
