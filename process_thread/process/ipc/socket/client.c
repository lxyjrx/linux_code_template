#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

//#define SOCK_PATH "/tmp/local_server.sock"
#define SOCK_PATH "/tmp/epoll_uds.sock"
#define BUF_SIZE 1024

int main(int argc, char const *argv[])
{
	int cfd;
	struct sockaddr_un serv_addr;
	char buf[BUF_SIZE];
	ssize_t n;

	//1、创建通信套接字
	if((cfd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);	
	}

	//2、初始化服务端地址结构
	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sun_family = AF_UNIX;
	strcpy(serv_addr.sun_path, SOCK_PATH);

	//3、连接服务端
	if (connect(cfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
	{
		perror("connect");
		close(cfd);
		exit(EXIT_FAILURE);	
	}
	printf("connect to server.\n");

	//发送数据并接收回显
	const char *msg = "hello from client\n";

	if (write(cfd, msg, strlen(msg)) == -1)
	{
		perror("write");
		close(cfd);
		exit(EXIT_FAILURE);
	}
	printf("client sent: %s", msg);

	//读取服务端回显的数据
	memset(buf, 0, BUF_SIZE);
	n = read(cfd, buf, BUF_SIZE);
	if (n == -1)
	{
		perror("read");
	}
	else if (n > 0)
	{
		printf("client received echo: %s", buf);
	}

	//5、关闭连接
	close(cfd);

	return EXIT_SUCCESS;	
}
