#include <stdio.h>


//枚举常量列表，枚举类型名可以省略
enum color{
		RED = 0,
		ORANGE,
		YELLOW = 1,
		GREEN
};

enum result{
			SUCCESS,
			FAIL,
			PENDING
};

enum file_permission {
					READ,
					WRITE,
					EXEC
};

int main(int argc, char const *argv[])
{
	enum color a = YELLOW;
	printf("color is %d\n", a);
	//文件权限标志
	int file_permiss_flag = READ | WRITE;

	printf("file permiss flag:%#x\n", file_permiss_flag);
	
	return 0;
}
