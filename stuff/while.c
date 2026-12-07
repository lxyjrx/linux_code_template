#include <stdio.h>

int main(int argc, char const *argv[])
{
	int i=1;

	do
	{
		printf("i = %10d\n", i);
	} while (++i <= 10);
	
	printf("i= %10d\n", i);

	//for (;;);
	//while(1) 	//没有循环体就直接往下走了
	//	;

	
	return 0;
}