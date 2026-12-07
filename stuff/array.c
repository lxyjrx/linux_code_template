#include <stdio.h>

struct node
{
	int a;
	float b;
	char c;
	
	char msg[0];	//零长数组,本身不分配内存,但是可以使用额外分配的堆内存
};

static int func(int len, int array[len])
{
	int ret = 0;

	return ret;
}

int main(int argc, char const * *argv)
{
	int a[3] = {100, 200, 300};

	a[0] = 100;
	a[1] = 200;
	a[2] = 300;

	int a1[100] = {[0 ... 49]=100, [50 ... 99]=200};

	//变长数组不可以直接初始化
	int b = 10;
	int arr1[b]; 
	for(int k=0; k<b; k++)
	{
		arr1[k] = 100;
	}
	func(b, arr1);

	int c = 10;
	int arr2[c]; 
	func(c, arr2);
	
	return 0;
}
