#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//设计单向链表节点
typedef struct node
{
	int data;
	struct node *next;
}linklist;

//设计链队列
typedef struct
{
	linklist *front;	//队头指针
	linklist *rear;		//队尾指针
}linkqueue;

//初始化空链队列
linkqueue * init_queue(void)
{
	linkqueue *sq = (linkqueue *)malloc(sizeof(linkqueue));
	if(NULL != sq)
	{
		sq->front = sq->rear = (linklist *)malloc(sizeof(linklist));
		if(NULL != sq->front)	//初始化链表头节点
		{
			sq->front->next = NULL;
		}
	}

	return sq;
}

//判断是否空队
bool is_empty(linkqueue *sq)
{
	return sq->front == sq->rear;
}

//出队
bool out_queue(linkqueue *sq, int *res)
{
	//先判断是否空队(f == r)
	if (is_empty(sq))
		return false;

	*res = sq->front->next->data;

	linklist *tmp = sq->front->next;
	sq->front->next = sq->front->next->next;

	free(tmp);

	//出队之后检查头节点后面是否为空, 是就把队尾指针重新指向头节点
	if(NULL == sq->front->next)
	{
		sq->rear = sq->front;
	}

	return true;
}

bool en_queue(int n, linkqueue *sq)
{
	//先创建新节点
	linklist *new = (linklist *)malloc(sizeof(linklist));
	if (NULL != new)	//队尾插入新节点
	{
		new->data = n;
		new->next = NULL;
		
		sq->rear->next = new;
		sq->rear = new;

		return true;
	}

	return false;
}

//遍历队列并打印数据
void show(linkqueue *sq)
{
	linklist *p = sq->front->next;

	while(NULL != p)
	{
		printf("%d\t", p->data);
		p = p->next;
	}
	printf("\n");
}

int main(int argc, const char **argv)
{
	linkqueue *sq;
	int m;

	sq = init_queue();	//初始化空链队列

	int n;
	while(1)
	{
		if(1 == scanf("%d", &n))	//用户输入整数就入队
		{
			if(-1 == n)	//用户输入-1就退出程序
			{
				break;
			}

			if(!en_queue(n, sq))
			{
				printf("en queue failed\n");
				break;
			}
			else
			{
				printf("%d is in of queue\n", n);
				show(sq);
			}
		} 
		else	//输入字母就出队
		{
			if(!out_queue(sq, &m))
			{
				printf("out of queue failed\n");
				break;
			}
			else
			{
				printf("%d is out of queue\n", m);
				show(sq);
			}

			while(getchar() != '\n');	//清理无效输入
		}
	}

	while(1)
	{
		if(is_empty(sq))
		{
			free(sq->front);	//释放头节点堆内存
			free(sq);	//释放链队列堆内存
			break;
		}

		out_queue(sq, &m);
	}
	
	return 0;
}