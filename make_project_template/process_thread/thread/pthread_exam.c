#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

//线程如何创建？

struct params 
{
	char *buf;
	int *pdata;
	int *pspace;
};

//线程例程
void *routine(void *arg)
{
	struct params *arg_ptr;

	arg_ptr = (struct params *)arg;

	while (1)
	{
		while(*arg_ptr->pdata == 0);
		(*(arg_ptr->pdata))--;
		if (!strncmp(arg_ptr->buf, "quit", strlen("quit")))
		{
			break;
		}

		printf("bytes: %ld\n", strlen(arg_ptr->buf));
		(*(arg_ptr->pspace))++;
	}

	return NULL;
}

int main(int argc, const char **argv)
{
	pthread_t tid;

	char buf[32];
	int data = 0;
	int space = 1;

	struct params arg = {buf, &data, &space};

	pthread_create(&tid, NULL, routine, (void *)&arg);


	while(1)
	{
		while(space == 0);
		space--;
		memset(buf, 0x0, 32);
		fgets(buf, 32, stdin);
		if (!strncmp(buf, "quit", strlen("quit")))
		{
			data++;
			break;
		}
		data++;
	}

	pthread_join(tid, NULL);

	pthread_exit(NULL);
}