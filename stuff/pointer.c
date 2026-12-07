#include <stdio.h>
#include <stdlib.h>

int func1(int a, float b)
{
	return 0;
}

int main(int argc, char const *argv[])
{
	int (*p1)(int a, float b) = NULL;
	p1 = &func1;

	int (**p2)(int a, float b) = NULL;
	p2 = &p1;

	int a = 100;
	//指针的定义
	int *p = &a;

	//指针的赋值
	int b = 201;
	p = &b;

	//解引用
	*p = 108;  // ==>b = 108;

	//取地址
	int *(*k) = &p;
	**k = 300; // ==>b = 300;

	int *(*(*j)) = &k; 
	***j = 306;

	//加减法
	int number[4] = {11, 22, 33, 44};
	p = number; // number==> &number[0],类型是int *
	
	p = p + 2; //向高地址偏移两个对象
	p = p - 2; //向低地址偏移两个对象
	//p2-p1的结果表示两者中间相差了多少个对象

	////////////////////////////////////////////////
	void *p5; //适用场景：动态内存malloc
	p5 = malloc(100);

	for (int i = 0; i < 25; i++)
	{
		*((int *)p5 + i)= i*25;		//void型指针必须强转为某一类型使用
	}

	for (int i = 0; i < 25; i++)
	{
		printf("%d\n", *((int *)p5 + i) );
	}

	free(p5);
	p5 = NULL;

	double *p6 = (double *)malloc(20*sizeof(double));
	free(p6);
	p6 = NULL;

	//野指针很危险
	int *p7 = NULL; //空指针 0x0 ... 0x08048000是不可访问区域

	printf("%lu\n", sizeof(p7)); 
	p7 = &(int){12345};	//C99引入新特性,可以创建匿名对象
	*p7 = 123;
	printf("匿名对象：%d\n", *p7);


	return 0;
}
