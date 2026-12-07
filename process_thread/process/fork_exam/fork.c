#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

static int a = 100;

int main(int argc, const char **argv)
{	
	int b = 200;
	printf("[%d]\n", __LINE__);
	
	int *p = (int *)malloc(sizeof(int));
	*p = 300;

	pid_t pid = fork();
	if(0 < pid)	//parent
	{
		sleep(1);
		printf("a = %d\n", a);
		printf("b = %d\n", b);
		printf("*p = %d\n", *p);
	}
	else if(0 == pid)	//child
	{
		a = 1000;
		b = 2000;
		*p = 3001;
		printf("[child]a = %d\n", a);
		printf("[child]b = %d\n", b);
		printf("[child]*p = %d\n", *p);
	}
	else
	{
		perror("fork failed");
		exit(1);
	}


	printf("[%d]\n", __LINE__);

	return 0;
}
