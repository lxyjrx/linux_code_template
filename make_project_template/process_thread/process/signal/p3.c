#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

//信号处理函数
void f(int sig, siginfo_t *info, void *ucontext)	//ucontext->寄存器、PC、栈指针
{
	printf("catch sig: %d\n", sig);
	printf("info: %d\n", info->si_int);
}

int main(int argc, const char **argv)
{
	printf("my PID: %d\n", getpid());

	struct sigaction act;
	memset(&act, 0x0, sizeof(act));
	act.sa_sigaction = f;
	act.sa_flags = SA_SIGINFO;

	sigaction(SIGINT, &act, NULL);	

	pause();

	return 0;
}