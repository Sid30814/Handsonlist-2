/*
============================================================================
Name : 20writer.c
Author : Siddhesh Sandeep Mahajan
Description : Write two programs so that both can communicate by FIFO -Use one way communication.
Date: 23 Sept 2025
============================================================================
*/
 #include<unistd.h>
#include<stdio.h>
#include<string.h>
#include<fcntl.h>
#include<stdlib.h>
 int main(){
	 int fd;
	 char *fifo="myfifo";
	 char msg[100];
	 fd = open(fifo,O_WRONLY);
	 if(fd==-1){
		 perror("open");
		 exit(1);}
	 printf("Enter the message ");
	 fgets(msg,sizeof(msg),stdin);
	 write(fd,msg,strlen(msg)+1);
	 close(fd);
	 return 0;}
	 /*
-------------------------------------------------------
output
terminal 1
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ gcc 20writer.c -o writer
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./writer
Enter the message hello siddhesh this side
terminal 2
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ gcc 20reader.c -o reader
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./reader
recieved hello siddhesh this side

*/

