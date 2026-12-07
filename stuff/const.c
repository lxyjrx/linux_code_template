#include <stdio.h>


int main(int argc, char const *argv[])
{
	const int a = 100;	//初始化时赋值
	int *p = (int *)&a;
	*p = 201;
	printf("%d\n", *p);

	//常量指针，保护源数据
	const int *p1 = &a;
	
	//指针常量
	int *const p2 = (int *)p1;
	*p2 = 100;
	printf("%d\n", *p2);

	return 0;
}
