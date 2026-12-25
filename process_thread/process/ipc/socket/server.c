#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCK_PATH "/tmp/local_server.sock"
#define BUF_SIZE 1024


int main(int argc, char const *argv[])
{
	int lfd, cfd;
	struct sockaddr_un serv_addr, cli_addr;
	socklen_t cli_len;
	char buf[BUF_SIZE];
	ssize_t n;

	//1、创建监听的套接字(使用AF_UNIX)
	if ((lfd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	//2、清理可能残留的旧套接字文件 (防止 bind 失败)
	unlink(SOCK_PATH);

	//3、初始化地址结构并绑定
	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sun_family = AF_UNIX;
	strcpy(serv_addr.sun_path, SOCK_PATH);

	if (bind(lfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
	{
		perror("bind");
		exit(EXIT_FAILURE);
	}

	//4、监听连接请求
	if (listen(lfd, 5) == -1)
	{
		perror("listen");
		exit(EXIT_FAILURE);
	}
	printf("Server listening on %s...\n", SOCK_PATH);

	//5、阻塞等待客户端连接
	cli_len = sizeof(cli_addr);
	if((cfd = accept(lfd, (struct sockaddr *)&cli_addr, &cli_len)) == -1)
	{
		perror("accept");
		close(lfd);
		unlink(SOCK_PATH);
		exit(EXIT_FAILURE);
	}
	printf("client connected\n");

	//6、循环读取数据并回显
	while(1)
	{
		memset(buf, 0, BUF_SIZE);
		n = read(cfd, buf, BUF_SIZE);

		if (n == -1)
		{
			perror("read");
			break;
		}
		else if (n == 0)
		{
			printf("client closed the connection.\n");
			break;
		}

		printf("server received: %s\n", buf);

		//将收到的数据回显给客户端
		if(write(cfd, buf, n) == -1)
		{
			perror("write");
			break;
		}
	}

	//7、清理资源
	close(cfd);
	close(lfd);
	unlink(SOCK_PATH);

	return EXIT_SUCCESS;
}

