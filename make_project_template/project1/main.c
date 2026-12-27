#include "myhead.h"
#include <unistd.h>

int g_test1 = 100;

void testfunc(int param)
{
	for(int i=0; i<10; i++)
	{
		g_test1 += i;
	}
	printf("result = %d\n", g_test1);
}

int main(int argc, char const *argv[])
{
	int i=1, j=2;
	float f1=1.23, f2=2.34;

	printf("sum1: %d\n", int_sum(i, j));
	printf("sum2: %f\n", float_sum(f1, f2));
	
	while(1)
	{
		sleep(1);
		testfunc(0);
	}

	return 0;
}
