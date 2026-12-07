#include <stdio.h>
#include <errno.h>
#include <string.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSIZE 150

int main(int argc, char **argv)
{
	int fd1,fd2;
	int nread,nwrite;
	char buf[BUFSIZE] = {0};
	char *tmp = NULL;
	off_t ret;

	fd1 = open(argv[1], O_RDWR);
	if(-1 == fd1)
	{
		perror("open failed");
	}

	fd2 = open(argv[2], O_WRONLY|O_CREAT|O_TRUNC, 0666);
	if(-1 == fd2)
	{
		perror("open failed");
	}

	while(1)
	{
		nread = read(fd1, buf, BUFSIZE);
		if(-1 == nread)
		{
			perror("read failed");
			break;
		}
		else if(0 == nread)
		{
			printf("copy finished\n");
			break;
		}
		ret = lseek(fd1, 0, SEEK_CUR);
		printf("current offset:%d\n", (int)ret);

		tmp = buf;
		while(nread > 0)
		{
			nwrite = write(fd2, tmp, nread);
			if(-1 == nwrite)
			{
				perror("write failed");
				break;
			}
			nread -= nwrite;
			tmp += nwrite;
		}
	}
	ret = lseek(fd2, 0, SEEK_END);
	printf("size of [%s]: %d\n", argv[2], (int)ret);
	
	close(fd1);
	close(fd2);

	return 0;
}
