#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

//读写锁用于多用户读共享数据、少量写数据的场景

pthread_rwlock_t rwlock;
char global = 'X';	//共享资源

void *routine(void *arg)
{
	pthread_rwlock_rdlock(&rwlock);	//共享锁
	int i = 100000;
	while(i > 0)
	{
		fprintf(stderr, "[%c:%c]", *(char *)arg, global);
		i--;
	}
	pthread_rwlock_unlock(&rwlock);

	pthread_exit(NULL);
}

int main(int argc, const char **argv)
{
	pthread_t t1, t2, t3;

	pthread_rwlock_init(&rwlock, NULL);

	pthread_create(&t1, NULL, routine, "1");
	pthread_create(&t2, NULL, routine, "2");
	pthread_create(&t3, NULL, routine, "3");
	
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_join(t3, NULL);

	pthread_rwlock_destroy(&rwlock);	//销毁读写锁

	pthread_exit(NULL);
}