#include <stdio.h>
#include "myhead.h"

#define ARRAY_LEN 7

static int global1 = 0;

int main(int argc, const char* *argv)
{
	int src[ARRAY_LEN] = {1, 2, 3, 4, 5, 6, 7};
	int dst[ARRAY_LEN] = {0};

	f2();
	f3();
	//打印原数组
	for (int i = 0; i < ARRAY_LEN; i++)
	{
		printf("%d\t", src[i]);
	}
	printf("\n");
	
	//反转数组
	invert_arr(ARRAY_LEN, src, dst);

	//打印结果数组
	for (int i = 0; i < ARRAY_LEN; i++)
	{
		printf("%d\t", dst[i]);
	}
	printf("\n");

	return 0;
}
