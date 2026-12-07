#include <stdio.h>

#define PI 3.14	//PI就是符号常量

//3种写法
//带参宏定义
#define MAX(a, b)	\
		({ \
			typeof(a) _a = a; \
			typeof(b) _b = b; \
			(void)(&_a == &_b); \
			(_a) > (_b) ? (_a) : (_b);	\
		})	//语句表达式	

//#define MAX(a, b) ((a) > (b) ? (a) : (b))

//#define MAX(a, b) (max(a, b))

#define MACRO(data, i) \
			(printf("%d\n", data##i))

static inline int max(int a, int b)
{
	return a > b ? a : b;
}

//语句表达式的结果是最后一个表达式的值
#define VAL \
			({\
			    int a = 1;	\
			    int b = 2;	\
			    int res;	\
			    if (a > b)	\
			    	res = a;	\
			    else	\
			    	res = b;	\
			    res;  /*最后一个表达式不能是if、for、while、变量声明*/ \
			})

int main(int argc, char const *argv[])
{
	float r = 2.3;
	printf("r = %f\n", 2 * PI * r);

	int a = 1;
	int b = 2;
	int res;
	//res = max(a, b++);
 	res = MAX(a, b++);	//正确写法是把b++;单独写一行

	printf("a=%d\n", a);
	printf("b=%d\n", b);
	printf("res=%d\n", res);

	int data1 = 100, data2 = 200;

	MACRO(data, 1);
	MACRO(data, 2);

	printf("data1 is %d\n", VAL);

	return 0;
}
