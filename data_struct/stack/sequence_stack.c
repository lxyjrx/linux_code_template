#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

//本文件使用顺序栈实现36进制内任意进制正整数转任意进制正整数的功能
//并且只支持十进制负整数转任意进制(先转二进制，再转十进制，最后转目标进制)
//思路：任意进制==>十进制==>目标进制

#define STACK_DEPTH	50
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
		seq_stack_ptr->stack = calloc(size, sizeof(int));	//分配堆栈空间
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
	long long answer = 0;	//记录输入的十进制整数
	char input_data[33] = {0}; 	//存储输入的进制位
	long long valid_data[32];
	char buf[33] = {0};	//存储十进制负整数的转换结果
	char tmp_buf[33]; 	//存储十进制负整数的二进制位

	struct seq_stack *s = init_stack(STACK_DEPTH);	//先初始化一个空栈
	int result[100] = {0};
	int *res_ptr = result ;
	
	printf("请输入当前进制类型: ");
	scanf("%d", &current_base);

	if(10 == current_base)
	{
		printf("请输入要转换的整数: ");
		scanf("%lld", &answer);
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
		/* 直接让十进制负整数以2/8/16进制形式转换成字符串并打印输出 */
		switch(target_base)	
		{
			case 2:
				snprintf(buf, sizeof(buf), "%llb", answer);
				printf("%s\n", buf);
				break;
			case 8:
				snprintf(buf, sizeof(buf), "%llo", answer);
				printf("%s\n", buf);
				break;
			case 16:
				snprintf(buf, sizeof(buf), "%llx", answer);
				printf("%s\n", buf);
				break;
			default:
				printf("not support!!!\n");
		}

		long long temp = -answer;
		int tmp_len = 0;

		/* 把负整数当作正整数处理，二进制位入栈 */
		while(temp > 0)
		{
			if(push(temp % 2, s) == false)	//将answer除以target_base的余数入栈
			{
				printf("push failed\n");
				exit(1);
			}

			tmp_len++;
			temp = temp / 2;
		}

		while(1)
		{
			if(pop(s, res_ptr) == false)	//将栈顶元素出栈，放到result
			{
				break;
			}
			
			res_ptr++;
		}

		/* 把结果二进制位转成字符 */
		res_ptr = result;
		for(int i=0; i<tmp_len; i++)
		{
			if(res_ptr[i] == 1)
				tmp_buf[32-tmp_len+i] = '1';
			else
				tmp_buf[32-tmp_len+i] = '0';
		}

		/* 整体取反码 */
		for(int i=0; i<tmp_len; i++)
		{
			if(tmp_buf[31-i] == '1')
				tmp_buf[31-i] = '0';
			else
				tmp_buf[31-i] = '1';
		}

		/* 整体取补码 */
		if(tmp_buf[31] == '0')
		{
			tmp_buf[31] = '1';
		}
		else
		{
			tmp_buf[31] = '0';
			for(int i=1; i<tmp_len; i++)
			{
				if((tmp_buf[31-i] == '1'))
				{
					tmp_buf[31-i] = '0';
				}	
				else
				{
					tmp_buf[31-i] = '1';
					break;
				}
			}
		}

		/* 32位符号位和高位补1 */
		for(int i=0; i<32-tmp_len; i++)
		{
			tmp_buf[i] = '1';
		}

		/* 拷贝字符串，用于后续处理 */
		tmp_buf[32] = '\0';
		//printf("%s\n", tmp_buf);
		strncpy(input_data, tmp_buf, strlen(tmp_buf)+1);
		//printf("%s\n", input_data);
		current_base = 2;
		answer = 0;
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
			printf("转换前%d进制数以10进制表示 = %lld\n", current_base ,answer);
			break;
		case 8:
			printf("转换前%d进制数以10进制表示 = %lld\n", current_base ,answer);
			break;
		case 10:
			printf("转换前%d进制数以10进制表示 = %lld\n", current_base, answer);
			break;
		case 16:
			printf("转换前%d进制数以10进制表示 = %lld\n", current_base, answer);
			break;
		default:
			printf("转换前%d进制数以10进制表示 = %lld\n", current_base, answer);
	}
#endif

	/* 解析出所有的目标进制位并入栈 */
	while(answer > 0)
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
	if (target_base == 8)
	{
		printf("0");
	}
	else if (target_base == 16)
	{
		printf("0x");
	}

	/* 打印出所有出栈的目标进制位 */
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