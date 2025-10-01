#include<unistd.h>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<arpa/inet.h>
#define PORT 8080
#define BUFFER_SIZE 1024

int main(){
int sock =0;
struct sockaddr_in server,client;
char buffer[1024]={0};
server_fd = socket(AF_INET,SOCK_STREAM,0);
server.sin_family =AF_INET;
server.sin_port= htons(PORT);
server.sin_addr.s_addr= INADRR_ANY;
bind(server_fd,(struct sockaddr*)&server,sizeof(server));
listen(server_fd,3);
int c= sizeof(client);
client_fd=accept(server_fd,(struct sockaddr*)&client,(socklen_t*)&c);
read(client_fd,buffer,sizeof(buffer));
printf("client says : %s \n",buffer);
char *reply ="hello";
send(client_fd,reply, strlen(reply));
		
close(client_fd);
close(server_fd);
return 0;}
