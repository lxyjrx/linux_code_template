#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#include <sys/wait.h>

int main(int argc, const char **argv)
{
	int ret;
	pid_t pid = fork();
	if(0 < pid)	//parent
	{
		printf("parent PID: %d, PPID: %d\n", getpid(), getppid());

		int status;
		waitpid(0, &status, WNOHANG);	//设置非阻塞等待
		printf("child exit code: %d\n", WEXITSTATUS(status));
	}
	else if(0 == pid)	//child
	{
		ret = execl("./child_proc", "./child_proc", "abcd", NULL);
		//char *argv[] = {"./child_proc", "abc", "2", "3", NULL};
		//ret = execv("./child_proc", argv);
		//ret = execl("/usr/bin/ls", "ls", "-l", NULL);
		//ret = execlp("ls", "ls", "-l", NULL);
		if(-1 == ret)
		{
			perror("exec new program failed!!!");
			exit(1);
		}
	}

	exit(0);
}
