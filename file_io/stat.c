#include <stdio.h>
#include <unistd.h>

#include <sys/stat.h>
#include <sys/sysmacros.h>

////////////////////////////////////////////////
//除了目录文件和套接字文件，其他文件都能用open()打开
//可以用open创建普通文件，其他文件都有特殊方式创建
////////////////////////////////////////////////

// * 获取并打印出文件属性 * /
int main(int argc, char **argv)
{
	struct stat buf;

	if (argc != 2)
	{
		printf("Usage: %s <pathname>\n", argv[0]);
		return -1;
	}

	stat(argv[1], &buf);
	if(S_ISREG(buf.st_mode))
	{
		printf("major:%d, minor:%d\n", major(buf.st_dev), minor(buf.st_dev));
	}
	else if (S_ISCHR(buf.st_mode) || S_ISBLK(buf.st_mode))
	{
		printf("major:%d, minor:%d\n", major(buf.st_rdev), minor(buf.st_rdev));
	}

	return 0;
}

