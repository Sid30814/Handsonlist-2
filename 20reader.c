/*
============================================================================
Name : 20reader.c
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
       char buff[100];
fd=open(fifo,O_RDONLY);
if(fd==-1){
	perror("open");
	exit(1);
}
read(fd,buff,sizeof(buff));
printf("recieved %s\n",buff);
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
