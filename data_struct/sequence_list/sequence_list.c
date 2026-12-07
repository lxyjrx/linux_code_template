#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>

//支持的操作：初始化、插入、删除、查询、判断是否为空或满、销毁
//在顺序存储当中，是用节点的物理位置来反映它们的逻辑关系的

#define SIZE 100	//数组长度

typedef int datatype;

//设计顺序表
typedef struct sequence_list
{
	datatype data[SIZE];
	int last;
}*list;

//顺序表的初始化
list init_list(void)
{
	list sl = (list)malloc(sizeof(struct sequence_list));
	if(sl != NULL)
	{
		sl->last = -1;
	}

	return sl;
}

//顺序表的销毁
void destroy_list(list sl)
{
	free(sl);
}

//判断顺序表是否为满
bool isfull(list sl)
{
	return sl->last >= (SIZE -1);
}

//判断顺序表是否为空
bool isempty(list sl)
{
	return sl->last == -1;
}

void show_list(list sl)
{
	int i;
	for (i = 0; i <= sl->last; i++)
	{
		printf("%d\t", sl->data[i]);
	}
	printf("\n");
}

//顺序表的插入操作
bool insert_list(datatype n, list sl)
{
	if(isfull(sl))
	{
		return false;
	}
	else
	{
		int pos;
		for (pos = 0; pos <= sl->last; pos++)
		{
			if(sl->data[pos] > n)
				break;
		}

		int j;
		for (j = sl->last; j >= pos; j--)
		{
			sl->data[j+1] = sl->data[j];
		}
		//插入新数据		
		sl->data[j+1] = n;
		sl->last++;
		
		return true;
	}
}

//删除操作
bool remove_list(datatype n, list sl)
{
	if(isempty(sl))	//先判断表是否为空
		return false;

	int pos;
	for (pos = 0; pos <= sl->last; pos++)
	{
		if(sl->data[pos] == n)
			break;
	}

	//查无此人，直接返回
	if(pos > sl->last)
		return false;

	int i;
	for(i = pos+1; i <= sl->last; i++)
	{
		sl->data[i-1] = sl->data[i];
	}

	sl->last--;
	return true;
}

//查询操作
bool query_list(datatype n, list sl)
{
	if(isempty(sl))	//先判断表是否为空
		return false;

	int pos;
	for (pos = 0; pos <= sl->last; pos++)
	{
		if(sl->data[pos] == n)
			break;
	}

	if(pos > sl->last)
		return false;

	return true;
}

int main(int argc, char const *argv[])
{
	list sl = NULL;
	int n;

	sl = init_list();	//初始化一个空的顺序表
	if(sl == NULL)
	{
		printf("init list failed:%s\n", strerror(errno));
		exit(1);
	}

	while(1)
	{
		scanf("%d", &n);

		if(n > 0 )
		{
			if(insert_list(n, sl))
			{
				show_list(sl);
			}
			else
			{
				printf("insert failed\n");
				exit(2);
			}

		}
		else if(n < 0)
		{
			if(remove_list(-n, sl))
			{
				show_list(sl);
			}
			else
			{
				printf("remove failed\n");
				exit(3);
			}
		}
		else
		{
			break;
		}
	}

	scanf("%d", &n);
	if(query_list(n, sl))
	{
		printf("%d\n", n);
	}
	else
	{
		printf("query failed\n");
	}

	//退出程序前销毁顺序表
	destroy_list(sl);
	sl = NULL;
	
	return 0;
}

// 顺序表的优缺点
//缺点：节点数据的移动是成片的，非常低效的
//     不知道要分配多少内存，频繁分配和释放内存
//