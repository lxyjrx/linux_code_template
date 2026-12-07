#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

static void f1(void)
{
	printf("[%s] is calling\n", __FUNCTION__);
}

static void f2(void)
{
	printf("[%s] is calling\n", __FUNCTION__);
}

int main(int argc, const char **argv)
{
	atexit(f1);
	atexit(f2);

	printf("==========");

	exit(0);
}
