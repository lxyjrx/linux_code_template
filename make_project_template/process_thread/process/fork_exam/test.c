#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, const char **argv)
{
	int a;
	scanf("%d", &a);

	while(1)
	{
		printf("a = %d\n", a);
		sleep(1);
	}

	exit(0);
}
