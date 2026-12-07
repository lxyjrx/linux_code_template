#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t m;

void *routine(void *arg)
{
	char *msg = (char *)arg;

	pthread_mutex_lock(&m);
	while(*msg != '\0')
	{
		fprintf(stderr, "%c", *msg);
		usleep(100);
		msg++;
	}
	pthread_mutex_unlock(&m);

	pthread_exit(NULL);
}

int main(int argc, const char **argv)
{
	pthread_t t1, t2;

	pthread_mutex_init(&m, NULL);

	pthread_create(&t1, NULL, routine, "AAAAAAAAAA");
	pthread_create(&t2, NULL, routine, "BBBBBBBBBB");

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);

	printf("\n");
	
	pthread_mutex_destroy(&m);

	pthread_exit(NULL);
}