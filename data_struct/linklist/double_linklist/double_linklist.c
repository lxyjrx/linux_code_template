#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

//双向循环链表支持的操作：初始化、插入、删除、遍历、移动、销毁、判断是否为空
#define ARR_LEN 10

typedef int datatype;

//设计链表节点
typedef struct node
{
	datatype data;
	struct node *prev;
	struct node *next;
}node, *list;

//链表初始化操作
list init_list(void)
{
	list head = malloc(sizeof(node));	//申请头节点内存
	if(head != NULL)	//初始化头节点
	{
		head->prev = head;
		head->next = head;
	}
	
	return head;
}

//创建新节点
list new_node(datatype data)
{
	list new = malloc(sizeof(node));
	if(NULL == new)
		return false;

	new->data = data;
	new->prev = new->next = NULL;

	return new;
}

//插入操作(尾插)
void list_add_tail(list new, list head)
{
	new->prev = head->prev;
	new->next = head;

	head->prev->next = new;
	head->prev = new;
}

//删除节点操作
void list_del(list p)
{
	p->prev->next = p->next;
	p->next->prev = p->prev;

	p->prev = p->next = NULL;
}

//移动操作，尾插
void list_move_tail(list p, list head)
{	
	list_del(p);
	list_add_tail(p, head);
}

//遍历操作
void show_list(list head)
{
	list pos = head->next;

	while(pos != head)
	{
		printf("%d\t", pos->data);
		pos = pos->next;
	}
	printf("\n");
}

//特定重排操作
void rearrange(list head)
{
	list pos = head->prev;
	list tmp = head->prev;

	while(pos != head)
	{
		if(pos->data % 2 == 0)	//偶数
		{
			list_move_tail(pos, head);	//将pos指向的节点移动到head前面
			pos = tmp;	
		}
		else	//奇数，则记录下当前位置，以便待会从这个位置继续向左遍历
		{
			tmp = pos;	//
		}

		pos = pos->prev;
	}
}

//实现奇数升序、偶数降序功能
int main(int argc, const char **argv)
{
	int i, n;
	int array[ARR_LEN] = {0};

	list head = init_list();	//初始化一个空链表
	if(NULL == head)
	{
		perror("init list failed");	//perror自动换行，且输出到 stderr，不是 stdout；
	}

	for (i=0; i<10; i++)
	{
		scanf("%d", &array[i]);
	}

	//将数据1~10插入链表
	for (i=0; i<ARR_LEN; i++)
	{
		//创建新节点
		list new = new_node(array[i]);

		//把新节点插入链表
		list_add_tail(new, head);
	}
	
	//遍历并打印所有节点数据 
	show_list(head);

	//重排链表
	rearrange(head);

	show_list(head);

	//销毁所有的数据节点
	//遍历内核链表，逐个释放
	
	return 0;
}
