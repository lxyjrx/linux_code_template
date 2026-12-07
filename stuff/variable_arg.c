#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

//变参函数声明，用于输入参数求和
double sumup(const char *format, ...);

int main(int argc, char const *argv[])
{
	int i = 100;
	char c = 'w';
	short s = 88;
	float f = 3.14;

	double answer = sumup("#i#c#s#f", i, c, s, f);
	printf("answer: %lf\n", answer);

	return 0;
}

//设计一个变参函数，用来计算输入参数的和
double sumup(const char *format, ...)
{
	va_list p;
	va_start(p, format);

	char args[10];
	int i, arg_num = 0;
	
	//遍历格式控制符字符串,解析所有输入参数的类型
	for (i=0; format[i]!='\0'; i++)
	{
		if (format[i] == '#')
		{
			args[arg_num] = format[++i];
			arg_num++;	//统计参数个数
		}
	}

	double ans = 0;

	int arg_int;
	double arg_double;

	for (i = 0; i < arg_num; i++)
	{
		switch(args[i])
		{
			case 'i':
			case 'c':
			case 's': 
					arg_int = va_arg(p, int);
					ans += arg_int;
					break;
			case 'f':
					arg_double = va_arg(p, double);
					ans += arg_double; 
					break;
			default:
				printf("format error!!!\n");
		}
	}
	va_end(p);

	return ans;
}
