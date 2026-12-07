#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#include <pthread.h>

//线程的分离和接合示例

//线程例程
void *routine(void *arg)
{
	//pthread_detach(pthread_self());	//指定将自己分离

	sleep(1);

	char *msg = "abcd";
	pthread_exit((void *)msg);
}

int main(int argc, const char **argv)
{
	pthread_t tid;
	pthread_attr_t attr;
	void *retval = NULL;

	pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);	//设置分离属性
	
	//pthread_create(&tid, NULL, routine, NULL);
	pthread_create(&tid, &attr, routine, NULL);

	if((errno=pthread_join(tid, &retval)) == 0)
	{
		printf("ret: %s\n", (char *)retval);
	}
	else
	{
		perror("pthread join failed");
	}

	pthread_exit(NULL);
}