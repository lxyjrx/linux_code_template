#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#include <sys/shm.h>

//共享内存如何使用？最简单的示例

#define SHMSIZE	256

int main(int argc, char const *argv[])
{
	int shmid;
	key_t key;
	char *p = NULL;

	//创建一块共享内存
	key = ftok(".", 0x1);	//工程目录 + project ID产生唯一key
	shmid = shmget(key, SHMSIZE, IPC_CREAT | 0666);
	if (-1 == shmid)
	{
		perror("share memory creat");
		exit(1);
	}

	//映射到本进程
	p = shmat(shmid, NULL, 0);	//可读可写

	memset(p, 0x0, SHMSIZE);

	//写共享内存
	fgets(p, SHMSIZE, stdin);

	sleep(10);
	
	shmdt(p);

	return 0;
}