#include <stdio.h>

int global1 = 100;
// static int global2 = 200;	//改变链接类型

void draw(int a)
{
	int x = 100;

	static int y = 50;	//改变存储期
}

static void sumup(int a, int b)
{

}

int main(int argc, char const *argv[])
{
	
	return 0;
}