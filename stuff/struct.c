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

//结构体成员不能包含函数
typedef struct book
{
	unsigned isbn;
	float price;
	char *name;

	//只在结构体内部使用，所以类型无需取名字
	struct
	{
		
	}s1;
	//无需取名字
	union 
	{
		struct 
		{
			int pages;
			float weight_g;
		} paper;              /* 纸质书特有属性 */

		struct 
		{
			size_t file_size;
			const char *file_path;
		} ebook;              /* 电子书特有属性 */
    	} data;
}book;

typedef struct node 
{
	int a;
	char b;
	short c;
}node;

int main(int argc, const char **argv)
{
	int a;
	float b;
	char c[3];

	book math;
	//指定成员初始化
	book english = {
				.name = "English",
				.price = 13.8,
				.data.paper.weight_g = 100.1
			};
	math = english;	//相同类型的结构体可以直接赋值
	
	//班级里一共有60本书，都是不同科目的
	book class[60];
	class[0].price = 13;
	class[0].data.paper.pages = 13;	//纸质书页数
	
	book *p = &math;

	math.price = 99.9;
	(*p).price = 100;
	p->price = 101;
	p->data.paper.pages = 18;
	p->name = "math";
///////////////////////////////////////////////////////////

	printf("size of node: %ld\n", sizeof(node));
	printf("size of book: %ld\n", sizeof(book));

	return 0;
}
