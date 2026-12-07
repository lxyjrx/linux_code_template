#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, const char **argv)
{
	int fd[2];

	pipe(fd);	//fd[0]=>read, fd[1]=>write

	pid_t pid = fork();
	if (pid > 0)	//parent
	{
		char buf[100];
		memset(buf, 0x0, 100);
		
		read(fd[0], buf, 100);
		printf("from child:%s\n", buf);
	}
	else if (pid == 0)	//child
	{
		char *msg = "hello, dad!";
		write(fd[1], msg, strlen(msg));
	}

	return 0;
}