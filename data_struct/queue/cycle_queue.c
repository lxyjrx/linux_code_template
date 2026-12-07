#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 100

//设计循环队列的管理结构体
typedef struct 
{
	int data[SIZE];
	int front;
	int rear;
}sequeue;

//初始化循环队列
sequeue * init_queue(void)
{
	sequeue *sq;
	sq = (sequeue *)malloc(sizeof(sequeue));
	if (NULL != sq)
	{
		sq->front = sq->rear = SIZE-1;
	}

	return sq;
}

//满队
bool is_full(sequeue *sq)
{
	return (sq->rear+1) % SIZE == sq->front;
}

//空队
bool is_empty(sequeue *sq)
{
	return sq->rear == sq->front;
} 

//入队
bool en_queue(int data, sequeue *sq)
{
	//先判断队列是否为满((r+1)%SIZE == f)
	if(is_full(sq))
		return false;
	
	sq->rear = (sq->rear + 1) % SIZE;
	sq->data[sq->rear] = data; 
	return true;
}

//出队
bool out_queue(sequeue *sq, int *res)
{
	if(is_empty(sq))
		return false;

	sq->front = (sq->front + 1) % SIZE;
	*res = sq->data[sq->front];

	return true;
}

void show(sequeue *sq)
{
	if (is_empty(sq))
		return;

	int i;
	for (i=(sq->front+1)%SIZE; i!=sq->rear; i=(i+1)%SIZE)
	{
		printf("%d\t", sq->data[i]);
	}
	printf("%d\n", sq->data[i]);
}

int main(int argc, char const *argv[])
{
	sequeue *sq;
	sq = init_queue();

	int n;
	int m;
	while(1)	
	{
		
		if(1 == scanf("%d", &n))	//用户输入整数就入队
		{
			if(!en_queue(n, sq))
			{
				printf("en queue failed\n");
			}
			else
			{
				printf("%d is in of queue\n", n);
				show(sq);
			}

			if(-1 == n)
			{
				break;
			}
		} 
		else	//输入字母就出队
		{
			if(!out_queue(sq, &m))
			{
				printf("out of queue failed\n");
			}
			else
			{
				printf("%d is out of queue\n", m);
				show(sq);
			}

			while(getchar() != '\n');	//清理无效输入
		}
	}

	free(sq);

	return 0;
}