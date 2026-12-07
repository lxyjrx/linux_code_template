#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>

//单向链表支持的操作：初始化、插入、删除、遍历、销毁、判断是否为空
typedef int datatype;

//设计链表节点
typedef struct node
{
	datatype data;
	struct node *next;	
}node, *list;

//创建一个节点
list new_node(datatype n)
{
	list new = malloc(sizeof(node));
	if(new != NULL)
	{
		new->data = n;
		new->next = NULL;
	}
	
	return new;
}

//链表的初始化操作
list init_list(void)
{
	list head = (list)malloc(sizeof(node));
	if(head != NULL)
	{
		head->next = NULL;
	}

	return head;
}

//链表的插入操作，头插还是尾插？这里选择尾插
void insert_list(list new, list head)
{
	list p = head;

	while(p->next != NULL)
	{
		p = p->next;
	}

	new->next = p->next;	//不管p的next是否指向空
	p->next = new;
}

//判断链表是否为空
bool is_empty(list head)
{
	return head->next == NULL;
}

//删除节点操作，包括释放内存
bool remove_list(datatype n, list head)
{
	//先判断链表是否为空
	if(is_empty(head))
		return false;

	list pos = head;

	//遍历链表，找到要删除的节点
	while(pos->next != NULL)
	{
		if(pos->next->data == n)
			break;

		pos = pos->next;
	}

	//没找到就直接返回
	if(NULL == pos->next)
		return false;

	//找到了就删除
	list tmp = pos->next;
	pos->next = pos->next->next;
	tmp->next = NULL;
	free(tmp);

	return true;
}

//遍历操作
void show_list(list head)
{
	list tmp = head->next;
	while(tmp != NULL)
	{
		printf("%d\t", tmp->data);
		tmp = tmp->next;
	}
	printf("\n");
}

//销毁链表
void destroy_list(list head)
{
	//遍历所有节点并逐个删除
	list tmp = head->next;	//tmp指向第一个数据节点
	while(tmp != NULL)
	{
		head->next = tmp->next;
		//释放节点内存
		tmp->next = NULL;
		free(tmp);

		tmp = head->next;
	}

	//释放头节点内存
	free(head);
}

//反转链表
void invert(list head)
{
	list p = head->next;
	head->next = NULL;

	list tmp;
	while(p != NULL)	//未反转部分不为空就一直反转
	{
		tmp = p->next;
		p->next = head->next;
		head->next = p;
		p = tmp;
	}
}

int main(int argc, const char **argv)
{
	//初始化一个空的单向链表
	list head = init_list();
	if(head == NULL)
	{
		printf("init single linklist failed\n");
		exit(1);
	}

	int n;
	while(1)
	{
		int ret = scanf("%d", &n);
		if(ret != 1)	//输入非数字就退出循环
		{
			break;
		}

		//创建新节点
		list new = new_node(n);
		if(new == NULL)
		{
			perror("creat new node failed");
		}

		//插入节点
		insert_list(new, head);
		//遍历所有节点
		show_list(head);

	}

	//反转链表
	invert(head);
	printf("反转后：\n");
	show_list(head);

	//删除指定节点数据
	getchar();
	printf("请输入要删除的节点数据: ");
	scanf("%d", &n);

	if(!remove_list(n, head))
	{
		printf("remove failed\n");
	}
	printf("已删除数据节点：\'%d\'\n", n);
	//再次反转
	invert(head);
	printf("再次反转后：\n");
	show_list(head);

	//销毁链表
	destroy_list(head);
	head = NULL;

	return 0;
}