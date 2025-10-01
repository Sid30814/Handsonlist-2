/*
============================================================================
Name : 18.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to find out total number of directories on the pwd.execute ls -l | grep ^d | wc ? Use only dup2.
Date: 1st Oct 2025
============================================================================
*/


#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>  
int main() {
    int p1[2], p2[2];
    pipe(p1); //  ls -l and grep
    pipe(p2); // grep and wc

    if (fork() == 0) { // child1: ls -l
     dup2(p1[1], STDOUT_FILENO); // ls writes to pipe1
        close(p1[0]);
       	close(p1[1]);
     close(p2[0]);
     close(p2[1]);
    execlp("ls", "ls", "-l", NULL);
       perror("execlp ls failed");
        exit(1);
    }

    if (fork() == 0) { // child2: grep ^d
        dup2(p1[0], STDIN_FILENO);  // read from pipe1
        dup2(p2[1], STDOUT_FILENO); // write into pipe2
        close(p1[0]);
       	close(p1[1]);
        close(p2[0]);
       	close(p2[1]);
        execlp("grep", "grep", "^d", NULL);
        perror("execlp grep failed");
        exit(1);
    }

    if (fork() == 0) { // child3: wc
        dup2(p2[0], STDIN_FILENO);  // read from pipe2
        close(p1[0]);
       	close(p1[1]);
        close(p2[0]);
       	close(p2[1]);
        execlp("wc", "wc", NULL);
        perror("execlp wc failed");
        exit(1);
    }

    // parent: close all
    close(p1[0]);
    close(p1[1]);
    close(p2[0]); close(p2[1]);

    // wait for children
    for (int i = 0; i < 3; i++) wait(NULL);

    return 0;
}
/*
output---------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 18.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
      0       0       0
*/
