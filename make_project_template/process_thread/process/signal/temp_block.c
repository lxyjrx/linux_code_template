#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

void f(int sig)
{
	int count = 5;
	if (sig == SIGUSR1)
	{
		while(count > 0)
		{
			fprintf(stderr, "a");
			sleep(1);
			count--;
		}
	}

	if (sig == SIGUSR2)
	{
		while(count > 0)
		{
			fprintf(stderr, "b");
			sleep(1);
			count--;
		}
	}
}

int main(int argc, const char **argv)
{
	signal(SIGUSR1, f);
	//signal(SIGUSR2, f);

	struct sigaction act;
	memset(&act, 0x0, sizeof(act));
	act.sa_handler = f;

	sigemptyset(&act.sa_mask);
	sigaddset(&act.sa_mask, SIGUSR1);	//设置SIGUSR2信号的临时阻塞掩码

	sigaction(SIGUSR2, &act, NULL);
	
	while(1)
	{
		pause();
	}

	return 0;
}