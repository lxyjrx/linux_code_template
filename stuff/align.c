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

///////////////////////////////////////////////
//结构体的成员必须做地址对齐
//结构体变量也要做地址对齐
//并且结构体的总大小必须是最大对齐系数（M值）的整数倍
///////////////////////////////////////////////

#pragma pack(1)
typedef struct node 	//M:	8
{
	char a;
	int b; //__attribute__((aligned(32)));
	short c;

	struct
	{			//M: 	8
		int i;
		float j;
		char *p;
	}d;
}node, *n;

int main(int argc, const char * *argv)
{	
	node node1;
	printf("size: %ld\n", sizeof(node1));

	return 0;
}
