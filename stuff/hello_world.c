#include <stdio.h>
#include <stdlib.h>

//尽量少用静态变量（数据）

//内部链接  
const int global1 = 1;
static int global3 = 0;	//静态存储期,程序结束才释放

//外部链接
extern const int global2 = 5;

//文件作用域
int a = 1;       

//函数原型作用域
int f1(int x, int y);	//x、y可以省略
int f2(int x, int y);

int main(int argc, const char **argv)
{
    //函数作用域
    //apple:
        //printf("err!!!\n");

    //代码块作用域
    int b = 0;	//自动存储期，退出作用域就释放
		
    int *p = malloc(100); //动态存储期,由用户手动释放
    free(p);	
    //goto apple;

    printf("hello world\n");
    printf("a = %d\n", a);

    return 0;
}

int f1(int x, int y)
{
    return 0;
}

int f2(int x, int y)
{
    return 0;
}
