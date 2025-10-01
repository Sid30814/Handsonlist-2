#include<stdio.h>
#include<fcntl.h>
#include<sys/mman.h>
#include<unistd.h>
#include<string.h>
int main(){
int fd= shm_open("/my_shm",O_CREAT | O_RDWR,0666);
ftruncate(fd,1024);
char *ptr = mmap(0,1024,PROT_WRITE,MAP_SHARED,fd,0);
char* msg;
scanf("enter the message",%s,msg);
strcpy(ptr,msg);
printf("data written %s\n",msg);
getchar();
munmap(ptr,1024);
close(fd);
shm_unlink("/my_shm");

}
