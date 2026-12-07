#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>


#define SIZE 100
#define FIFONAME	"/tmp/myfifo"

int main(int argc, const char **argv)
{
	if(access(FIFONAME, F_OK))	//not exist
	{
		mkfifo(FIFONAME, 0777);	//创建一个命名管道
	}

	int fd = open(FIFONAME, O_RDONLY);

	char buf[SIZE];
	while(1)
	{
		memset(buf, 0x0, SIZE);
		read(fd, buf, SIZE);

		printf("fron jack: %s\n", buf);
	}

	close(fd);
	
	return 0;
}