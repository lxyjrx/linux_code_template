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

//共享内存如何使用？

#define SHMSIZE	256
#define BUFSIZE	256

int main(int argc, char const *argv[])
{
	int shmid;
	key_t key;
	char *p = NULL;
	char buf[BUFSIZE] = {0};

	//创建一块共享内存
	key = ftok(".", 0x1);	//工程目录 + project ID产生唯一key
	shmid = shmget(key, SHMSIZE, IPC_CREAT | 0666);
	if (-1 == shmid)
	{
		perror("share memory creat failed");
		exit(1);
	}

	//映射到本进程
	p = shmat(shmid, NULL, 0);	//可读可写

	//读取共享内存
	memcpy(buf, p, BUFSIZE);

	int i = 0;
	while(buf[i++] != '\n')
		;
	buf[i-1] = '\0';

	printf("from jack: %s\n", buf);

	//解除映射
	shmdt(p);
	
	//删除共享内存
	shmctl(shmid, IPC_RMID, NULL);
	
	return 0;
}