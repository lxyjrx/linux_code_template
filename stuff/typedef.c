#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <strings.h>
#include <errno.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

void (*  signal(int sig, void (*func)(int)))(int);

int main(int argc, char const *argv[])
{
	typedef int INT;
	INT a; // ==>int a;

	typedef int A[5];
	A b;

	typedef void (*sighandle_t)(int);
	sighandle_t p ;

	sighandle_t signal(int sig, sighandle_t func);
	
	return 0;
}
