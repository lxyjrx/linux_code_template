#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

//本文件使用链式栈把十进制正整数转成八进制数

//设计链表节点
struct node
{
	int data;
	struct node *next;
};

//设计链式栈的管理结构体
struct link_stack
{
	struct node *top;
	int size;	//当前栈元素个数
};

//初始化一个空栈
struct link_stack *init_stack(void)
{
	struct link_stack *s = malloc(sizeof(struct link_stack));
	if (NULL != s)
	{
		s->top = NULL;
		s->size = 0;
	}

	return s;
}

//判断链式栈是否为空
bool is_empty(struct link_stack *s)
{
	return s->size == 0;
}

//入栈操作
void push(int data, struct link_stack *s)
{
	struct node *new = malloc(sizeof(struct node));
	if (NULL != new)
	{
		new->data = data;
	}

	new->next = s->top;
	s->top = new;
	s->size++;
}

//出栈操作
bool pop(struct link_stack *s, int *res)
{
	struct node *tmp = NULL;

	if(is_empty(s))
	{
		return false;
	}

	*res = s->top->data;	//先取走数据

	tmp = s->top;
	s->top = s->top->next;

	free(tmp);	//出栈就释放堆内存
	s->size--;

	return true;
}

int main(int argc, const char **argv)
{
	struct link_stack *ls_ptr = init_stack();
	int result;	
	int n;
	scanf("%d", &n);

	while(n > 0)
	{
		push(n%8, ls_ptr);

		n /= 8;
	}

	printf("0");
	while(1)
	{
		if(pop(ls_ptr, &result) == false)
			break;

		printf("%d", result);
	}
	printf("\n");

	free(ls_ptr);
	return 0;
}