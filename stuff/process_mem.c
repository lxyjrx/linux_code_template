#include <stdio.h>
#include <stdlib.h>

int global1 = 30;
int global2;

int main(int argc, const char **argv)
{ 
	int a = 100;	//栈内存
	int *p = malloc(20);//堆内存

	static int b = 20;//静态数据区
	static int c;//静态数据区

	printf("hello");	//标准IO的缓冲区,默认是全缓冲
	sleep(1);
	fflush(stdout);	//行缓冲

	return 0;
}
