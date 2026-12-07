#include <stdio.h>
#include <stdint.h>

unsigned long long factorial(unsigned short n)
{
	//递归的终止条件
	if(n == 1)
	{
		return 1;
	}

	return (factorial(n-1) * n);
}

//递归方式反转一个数组
void invert(int *a, unsigned int len)
{
	volatile int tmp;

	//头尾交换位置
	tmp = a[0];
	a[0] = a[len-1];
	a[len-1] = tmp;

	//数组长度为2或者3直接结束递归
	if(len <= 3)
	{
		return;
	}

	invert(a+1, len-2);
}

//递归计算n层汉诺塔的移动次数
unsigned int cal_hanoitower_move_step(unsigned short n)
{
	if(n == 1)
	{
		return 1;
	}

	//汉诺塔从a点移动到b点需要3个步骤
	return (2*cal_hanoitower_move_step(n-1)+1);
}

int main(int argc, const char * *argv)
{
	unsigned short n;

	scanf("%hu", &n);
	printf("n=%hu\n", n);	
	
	//计算n的阶乘,最多算到20!
	unsigned long long result = factorial(n);
	printf("%hu的阶乘是%llu\n", n, result);

	//反转一个数组
	int array[] = {1, 3, 5, 7, 11, 15, 26, 33};
	unsigned int len = sizeof(array) / sizeof(array[0]);
	
	printf("原数组:\n");
	for (int i = 0; i < len; i++)
	{
		printf("%-4d", array[i]);
	}
	printf("\n");

	invert(array, len);
	printf("反转数组:\n");
	for (int i = 0; i < len; i++)
	{
		printf("%-4d", array[i]);
	}
	printf("\n");
////////////////////////////////////////////////////////
	//计算汉诺塔的移动步数
	unsigned short num;
	scanf("%hu", &num);

	unsigned int steps = cal_hanoitower_move_step(num);
	printf("steps = %u\n", steps);

	return 0;
}
