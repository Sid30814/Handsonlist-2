/*
============================================================================
Name : 21prog1.c
Author : Siddhesh Sandeep Mahajan
Description : Write two programs so that both can communicate by FIFO -Use two way communication.
Date: 23 Sept 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

int main() {
  
 mkfifo("fifoa21", 0666);
    mkfifo("fifob21", 0666);
    int fd1 = open("fifoa21", O_RDWR);
    int fd2 = open("fifob21", O_RDWR);
    char msg[] = "Hello from program1";
    write(fd1, msg, strlen(msg)+1);
    char buf[100];
    read(fd2, buf, sizeof(buf));
    printf("Prog1 received: %s\n", buf);
    close(fd1);
    close(fd2);
   // unlink("fifoa21");
   // unlink("fifob21");

    return 0;
}
/*
output---------------------------------------------
terminal 1 
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 21prog1.c -o 21prog1
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./21prog1
Prog1 received: Hello from prog 2

terminal 2
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 21prog2.c -o 21prog2
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./21prog2
Program2 received: Hello from program1

*/
