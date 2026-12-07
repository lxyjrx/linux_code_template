#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

void f(int sig)
{
	printf("catch sig: %d\n", sig);
}

int main(int argc, const char **argv)
{
	printf("my PID: %d\n", getpid());

	signal(SIGINT, f);	


	sigset_t set;
	sigemptyset(&set);
	sigaddset(&set, SIGINT);
	sigaddset(&set, SIGHUP);
	sigprocmask(SIG_BLOCK, &set, NULL);	//阻塞信号

	int count = 10;
	while(count > 0)
	{
		printf("count: %d\n", count);
		count--;
		sleep(1);
	}

	sigprocmask(SIG_UNBLOCK, &set, NULL);	//解除阻塞
	
	pause();

	return 0;
}