#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#include "list.h"

//设计数据节点
struct node
{
	int data;
	//内核链表节点
	struct list_head list;
};
//初始化内核链表
struct node *init_list(void)
{
	struct node *head = malloc(sizeof(struct node));
	if(head != NULL)
	{
		INIT_LIST_HEAD(&head->list);	//初始化内核链表的头节点
	}

	return head;
}

//创建新的数据节点
struct node *new_node(int data)
{
	struct node *new = malloc(sizeof(struct node));
	if (NULL != new)
	{
		new->data = data;
		memset( (void *)&new->list, 0x0, sizeof(new->list));
	}

	return new;
}

//遍历链表并打印数据
void show(struct node *head)
{
	struct list_head *pos;
	struct node *p;

	list_for_each(pos, &head->list)
	{
		p = list_entry(pos, struct node, list);
		printf("%d\t", p->data);
	}
	printf("\n");
}

//遍历链表并销毁所有的数据节点和头节点
void destroy_list(struct node *head)
{
	struct list_head *pos;
	struct list_head *n;
	struct node *p;

	list_for_each_safe(pos, n, &head->list)
	{		
		p = list_entry(pos, struct node, list);
		list_del(pos);
		free(p);
	}

	head->list.prev = head->list.next = NULL;
	free(head);
}

//按特定顺序（奇数升序、偶数降序）重排数据
void rearrange(struct node *head)
{
	struct list_head *pos;	//链表节点的指针
	struct list_head *tmp = head->list.prev;
	struct node *p;	//数据节点的指针

	list_for_each_prev(pos, &head->list)
	{
		p = list_entry(pos, struct node, list);

		if(p->data % 2 == 0)	//偶数
		{
			list_move_tail(pos, &head->list);	//将p指向的链表节点移动到头节点前面
			pos = tmp;
		}
		else	//奇数
		{
			tmp = pos;
		}
	}
}

int main(int argc, const char **argv)
{
	struct node *head;
	head = init_list();

	int i,n;
	scanf("%d", &n);

	for (i=1; i<=n; i++)
	{
		struct node *new = new_node(i);
		list_add_tail(&new->list, &head->list);
	}

	show(head);

	//使用内核链表进行数据重排
	rearrange(head);
	show(head);

	//销毁所有数据节点和头节点
	destroy_list(head);
	
	return 0;
}
