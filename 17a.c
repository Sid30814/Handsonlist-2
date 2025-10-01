/*
============================================================================
Name : 17a.c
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

    if (fork() == 0) { 
       close(fd[0]); //child
      close(1);              
       dup(fd[1]);            // duplicate write end
      execlp("ls", "ls", "-l", NULL);
     perror("execlp failed");
        exit(1);
    } else { // parent
        close(fd[1]); 
    close(0);            
      dup(fd[0]);            // duplicate read end 
        execlp("wc", "wc", NULL);
        perror("execlp failed");
        exit(1);
    }
}
/*
output-----------------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 17a.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
     26     227    1808
*/
