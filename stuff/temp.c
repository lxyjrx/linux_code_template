#include <stdio.h>
#include <stdbool.h>

//可移植性数据类型
typedef long int32_t;

int main(int argc, char const *argv[])
{
	int a;

	short 	int age;
	long 	int b = 300L;
	unsigned long long c = 500ULL;

	printf("size of int:%ld\n", sizeof(int));
	printf("size of long:%ld\n", sizeof(long));
	printf("size of long long:%lu\n", sizeof(long long));

	printf("b = %ld\n", b);
	printf("c = %llu\n", c);



	unsigned char ch = '0';


	//浮点数的有效数字，float是6到7位，double是15到17位
	//浮点数的最小可识别精度和它自身数值大小有关
	float x = 0.001;
	float d = x + 5.8207E-11;
	float e = x + 5.8208E-11;

	if (x == d)
	{
		printf("x == d\n");
	}

	if (x == e)
	{
		printf("x == e\n");
	}


	//非零即真
	bool flag1 = true;
	bool flag2 = false;

	char *p = "1234";
	*p = 'e';

	return 0;
}