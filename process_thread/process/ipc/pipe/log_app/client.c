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
#include <time.h>

#define SIZE	100

int main(int argc, const char **argv)
{
	char msg[SIZE];
	time_t t;

	int fifofd = open("fifo", O_WRONLY);	//避免无效的死循环read

	while(1)
	{
		memset(msg, 0x0, SIZE);
		time(&t);
		snprintf(msg, SIZE, "[%d] %s", getpid(), ctime(&t));

		write(fifofd, msg, strlen(msg));

		sleep(1);
	}

	return 0;
}