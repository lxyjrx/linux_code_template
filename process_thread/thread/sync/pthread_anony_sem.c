#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

//使用posix匿名信号量实现两个线程同步通信

sem_t space, data;

//线程例程
void *routine(void *arg)
{
	char *buf = (char *)arg;

	while (1)
	{
		sem_wait(&data);
		if (!strncmp(buf, "quit", strlen("quit")))
		{
			break;
		}
		printf("bytes: %ld\n", strlen(buf));
		sem_post(&space);
	}

	return NULL;
}

int main(int argc, const char **argv)
{
	pthread_t tid;

	char buf[32];

	sem_init(&space, 0, 1);
	sem_init(&data, 0, 0);

	pthread_create(&tid, NULL, routine, (void *)buf);

	while(1)
	{
		sem_wait(&space);
		memset(buf, 0x0, 32);
		fgets(buf, 32, stdin);

		if (!strncmp(buf, "quit", strlen("quit")))
		{
			sem_post(&data);
			break;
		}
		sem_post(&data);
	}

	pthread_join(tid, NULL);

	/* 不再使用时销毁 */
	sem_destroy(&space);
	sem_destroy(&data);

	return 0;
}