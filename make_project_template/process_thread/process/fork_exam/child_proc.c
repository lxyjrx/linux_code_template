#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, const char **argv)
{
	printf("child PID: %d, PPID: %d\n", getpid(), getppid());
	
	int i;
	for(i=0; i<argc; i++)
	{
		printf("argv[%d]=%s\t", i, argv[i]);	
	}
	printf("\n");
	
	sleep(5);

	exit(88);
}
