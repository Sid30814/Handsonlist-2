/*
============================================================================
Name : 15.c
Author : Siddhesh Sandeep Mahajan
Description : Write a simple program to send some data from parent to the child process.
Date: 2 Sept 2025
============================================================================
*/

#include<unistd.h>
#include<stdio.h>
#include<string.h>
int main(){

	int fd[2]; pipe(fd);
			if(fork()){ //parent
			close(fd[0]);
			write(fd[1],"hello",6);
			close(fd[1]);
			}else { //child
			char buf[20];
			close(fd[1]);
			read(fd[0],buf,sizeof(buf));
			printf("child got : %s\n",buf);
			close(fd[0]);

			}}
/*
 output-----------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 15.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
child got : hello */

