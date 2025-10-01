/*
============================================================================
Name :14.c
Author : Siddhesh Sandeep Mahajan
Description :Write a simple program to create a pipe, write to the pipe, read from pipe and display on the monitor.
Date: 30 Sept 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];            
    pid_t pid;
    const char *msg = "Hello from parent through pipe!\n";
    char buf[128];
    ssize_t n;

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        
        close(fd[1]);                 
        n = read(fd[0], buf, sizeof(buf) - 1);
        if (n < 0) {
            perror("read");
            exit(1);
        }
        buf[n] = '\0';                
        printf("Child received: %s", buf);
        close(fd[0]);
        exit(0);
    } else {
        
        close(fd[0]);                 
        if (write(fd[1], msg, strlen(msg)) == -1) {
            perror("write");
            exit(1);
        }
        close(fd[1]);
        wait(NULL);                
    }

    return 0;
}
/*
output---------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 14.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Child received: Hello from parent through pipe!
*/
