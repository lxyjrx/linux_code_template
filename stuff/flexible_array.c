#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
	int a;
	float b;
	char c;

	char msg[0]; //本身不占内存，是零长数组
};

int main(int argc, char const **argv)
{
	char buf[100] = {[3]='0'};	//指定元素初始化
	//从标准输入读取一个字符串作为消息内容
	fgets(buf, 100, stdin);
	
	//计算消息长度
	int n = strlen(buf)+1;

	//去掉换行符
	buf[n-2] = '\0';
	n = strlen(buf)+1;

	//分配堆内存
	struct node *p = malloc(sizeof(struct node)+n);

	p->a = 100;
	p->b = 3.14;
	p->c = 'w';
	
	//拷贝消息到结构体
	strncpy(p->msg, buf, n);

	printf("malloced heap size:%10lu\n", sizeof(struct node)+n);
	printf("msg: %s\n", p->msg);
	printf("n = %d\n", n);
	
	//打印结构体存放的消息
	for(int i=0; i<n; i++)
	{
		printf("%c\n", p->msg[i]);
	}
	
	//释放堆内存
	free(p);

	return 0;
}
