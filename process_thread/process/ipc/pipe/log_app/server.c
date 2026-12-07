#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

#define SIZE	100

int main(int argc, const char **argv)
{
	int logfd = open("mylog", O_CREAT | O_WRONLY, 0666);

	mkfifo("fifo", 0666);

	int fifofd = open("fifo", O_RDWR);	//避免无效的死循环read

	char buf[SIZE];
	while(1)
	{
		memset(buf, 0x0, SIZE);
		read(fifofd, buf, SIZE);

		write(logfd, buf, strlen(buf));
	}

	return 0;
}