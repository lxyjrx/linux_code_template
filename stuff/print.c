#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

static inline double string_to_long(const char *str)
{
	double val;
	char *endptr = NULL;

	// ① 转换前必须清零 errno（标准库不会帮你清）
    	errno = 0;
    	
	val = strtod(str, &endptr);

    	// ② 先查 errno —— 判断溢出
    	if (errno == ERANGE) 
	{
		if (val == HUGE_VAL || val == -HUGE_VAL) 
		{	// 上溢：结果太大
        		printf("overflow\n");
		}
		else
		{
       			// 下溢：结果太小（val 接近 0）
        		printf("underflow\n");
		}
		return -1;
	}
    	// ③ 再查 endptr —— 判断转换是否发生
    	if (endptr == str) 
	{
        	printf("转换失败：没有识别到任何数字\n");
        	return -1;
    	}

    	// ④ 可选：检查尾部残留字符
    	if (*endptr != '\0') 
	{
        	printf("警告：尾部有多余字符 \"%s\"\n", endptr);
    	}

	return val;
}

int main(int argc, char const *argv[])
{
	int a = 0; 
	int b = 0;
	int ret = 0;
	char str[100] = {0};

	//输入两个int数据并且做有效性判断========================
	while(1)
	{
		ret = scanf("%d%d", &a, &b);
		if(ret == 2 && getchar() == '\n')
			break;

		//清理IO BUFFER
		while(getchar() != '\n');

		printf("请重新输入\n");

	}
	
	//打印输入的两个整数	
	//fprintf(stdout, "ret = %d\n", ret);
	printf("a = %d\n", a);
	printf("b = %d\n", b);
	

	//打印字符串
	//ret = scanf("%s", str);
	//printf("ret = %d\n", ret);
	//printf("%s\n", str);
	
	//文件IO编程
	FILE *fp = NULL;

	fp = fopen("a.txt", "w");
	//整数转字符串
	fprintf(fp, "%d", a);

	fclose(fp);

	char buf[50] = {0};

	snprintf(buf, strlen("1234567")+1, "%s", "1234567");
	fprintf(stdout, "buf:%s\n", buf);
	memset(buf, 0, sizeof(buf));
	
	char str2[] = "13.5890";
	double val = string_to_long(str2);
	printf("val = %lf\n", val);

	return 0;
}

