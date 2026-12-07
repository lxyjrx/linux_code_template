#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

//本文件使用顺序栈实现36进制内任意进制正整数转任意进制正整数的功能
//仅支持十进制负整数转2、8、16进制
//思路：任意进制==>十进制==>目标进制

#define STACK_SIZE	50
#define DEBUG_INFO	0

//设计顺序栈的管理结构体
struct seq_stack
{
	int *stack;	//栈底指针
	int size;	//栈深
	int top;	//栈顶下标
};

//初始化一个空栈
struct seq_stack *init_stack(int size)
{
	struct seq_stack *seq_stack_ptr = malloc(sizeof(struct seq_stack));
	if(NULL != seq_stack_ptr)	//初始化管理结构
	{
		seq_stack_ptr->stack = calloc(size, sizeof(int));
		seq_stack_ptr->size = size;
		seq_stack_ptr->top = -1;
	}

	return seq_stack_ptr;
}

//判断栈是否为满
bool is_full(struct seq_stack *s)
{
	return s->top == s->size-1;
}

//入栈操作
bool push(int data, struct seq_stack *s)
{
	if(is_full(s))
	{
		return false;
	}

	s->stack[++s->top] = data;

	return true; 
}

//判断栈是否为空
bool is_empty(struct seq_stack *s)
{
	return s->top == -1;
}

//出栈操作
bool pop(struct seq_stack *s, int *result)
{
	if(is_empty(s))
	{
		return false;
	}
	*result = s->stack[s->top--];

	return true;
}

int main(int argc, const char **argv)
{
	int current_base, target_base;
	int answer = 0;	//记录输入的十进制整数
	char input_data[50] = {0}; 	//存储输入的进制位
	int valid_data[50];
	char buf[32] = {0};	//存储十进制负整数的转换结果

	struct seq_stack *s = init_stack(STACK_SIZE);	//先初始化一个空栈
	int result[100] = {0};
	int *res_ptr = result ;
	
	printf("请输入当前进制类型: ");
	scanf("%d", &current_base);

	if(10 == current_base)
	{
		printf("请输入要转换的整数: ");
		scanf("%d", &answer);
	}
	else
	{
		printf("请输入要转换的整数: ");
		scanf("%s", input_data);
	}
	
	printf("请输入目标进制类型: ");
	scanf("%d", &target_base);

	if(answer < 0 )	//输入十进制的负整数只能转2、8、16
	{
		switch(target_base)
		{
			case 2:
				snprintf(buf, sizeof(buf), "%b", answer);
				printf("%s\n", buf);
				break;
			case 8:
				snprintf(buf, sizeof(buf), "%o", answer);
				printf("%s\n", buf);
				break;
			case 16:
				snprintf(buf, sizeof(buf), "%x", answer);
				printf("%s\n", buf);
				break;
			default:
				printf("unknown!!!\n");
		}

		free(s->stack);
		free(s);
		exit(0);
	}

	int i, j;
	int len = strlen(input_data);	//记录进制位长度

	//解析数字字符、字母字符
	for (i = 0; i < len; i++)
	{
		if(input_data[i] <= '9')
		{
			valid_data[i] = input_data[i] - '0';	//数字字符转整数
		}
		else if(input_data[i] <= 'Z')
		{
			valid_data[i] = input_data[i] - 55;	//大写字母字符转整数
		}
		else
		{
			valid_data[i] = input_data[i] - 87; //小写字母字符转整数
		}
	}

	//把所有进制位重新转成十进制整数
	for (i = 0; i < len; i++)
	{
		for(j = 0; j < len-i-1; j++)
		{
			valid_data[i] *= current_base;
		}
	}

	for (i = 0; i < len; i++)
	{
		answer += valid_data[i];
	}

#if DEBUG_INFO
	switch(current_base)
	{
		case 2:
			printf("转换前%d进制数以10进制表示 = %d\n", current_base ,answer);
			break;
		case 8:
			printf("转换前%d进制数以10进制表示 = %d\n", current_base ,answer);
			break;
		case 10:
			printf("转换前%d进制数以10进制表示 = %d\n", current_base, answer);
			break;
		case 16:
			printf("转换前%d进制数以10进制表示 = %d\n", current_base, answer);
			break;
		default:
			printf("转换前%d进制数以10进制表示 = %d\n", current_base, answer);
	}
#endif

	while(0 < answer)
	{
		//printf("%d\n", answer % target_base);
		if(push(answer % target_base, s) == false)	//将answer除以target_base的余数入栈
		{
			printf("push failed\n");
			exit(1);
		}

		answer = answer / target_base;
	}

	printf("转换后得到 %d 进制数: ", target_base);

	while(1)
	{
		if(pop(s, res_ptr) == false)	//将栈顶元素出栈，放到result
		{
			break;
		}

		if(*res_ptr > 9)
		{
			printf("%c", (*res_ptr + 55));
		}
		else
		{
			printf("%d", *res_ptr);
		}
		
		res_ptr++;
	}

	printf("\n");

	//退出程序之前要释放堆内存
	free(s->stack);
	free(s);

	return 0;
}