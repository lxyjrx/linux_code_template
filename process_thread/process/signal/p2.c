#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

int main(int argc, const char **argv)
{
	pid_t p1;

	scanf("%d", &p1);

	kill(p1, SIGINT);

	return 0;
}