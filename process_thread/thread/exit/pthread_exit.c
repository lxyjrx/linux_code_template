#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <errno.h>

#include <pthread.h>

void *routine(void *arg)
{
	int i = 10000;
	while(i > 0)
	{
		fprintf(stderr, "%c", 'A');
		i--;
	}

	char *msg = "hello";

	pthread_exit((void *)msg);
}

int main(int argc, const char **argv)
{
	pthread_t tid;
	void *ret_val;
	
	pthread_create(&tid, NULL, routine, NULL);

	pthread_join(tid, &ret_val);
	printf("msg: %s\n", (char *)ret_val);

	pthread_exit(NULL);

	return 0;
}