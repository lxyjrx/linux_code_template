#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char const *argv[])
{
	char *p = (char *)malloc(100);
	bzero(p, 100);
	

	int *k = calloc(25, sizeof(int));	//相当于一个匿名数组，且自动清0

	p = realloc(p, 201);
	free(p);

	free(k);

	return 0;
}