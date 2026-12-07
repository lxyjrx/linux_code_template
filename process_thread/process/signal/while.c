#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, const char **argv)
{
	int i = 1;
	while(1)
	{
		sleep(1);
		printf("%d\n", i);
		i++;
	}

	return 0;
}