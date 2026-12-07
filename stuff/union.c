#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <strings.h>
#include <errno.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

struct student
{
	int age;
	float score;
	char *name;

	//所有成员共享同一块内存,设计初衷是存放非此即彼的互斥对象
	union
	{
		char a;
		int i;
		float f; 
	}mytext;	//占最大成员的大小空间
};


int main(int argc, char const *argv[])
{
	struct student Li;

	Li.age = 15;
	Li.mytext.a ='w';

	return 0;
}