
#include <stdio.h>

static void f1(void)
{
	printf("f1\n");
}

void f2(void)
{
	printf("f2\n");
}

//数组反转
int invert_arr(int len, int *src, int *dst)
{
	int i;
	for (i = 0; i < len; i++)
	{
		dst[i] = src[len-1-i];
	}

	return 0;
}