#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

//只能拷贝纯二进制文本

int main(int argc, char **argv)
{
	int nread,nwrite;	//表示数据块大小

	FILE *fp1 = fopen(argv[1], "r");
	if(NULL == fp1)
	{
		perror("open failed");
		exit(1);
	}

	FILE *fp2 = fopen(argv[2], "w");
	if(NULL == fp2)
	{
		perror("open failed");
		exit(1);
	}

	char *buf = (char *)calloc(5, 20);	//malloc 100bytes
	char *tmp = buf;
	while(1)
	{
		long begin = ftell(fp1);	//读取前获取文件当前位置
		nread = fread(buf, 20, 5, fp1);
		if(-1 == nread)
		{
			perror("read failed");
			break;
		}
		else if(5 > nread)	//hits the end
		{
			long end = ftell(fp1);	//读取结束后发现已读的块数量不足5块就再获取位置
			fwrite(buf, end-begin, 1, fp2);
			printf("copy finished\n");
			break;
		}
		
		while(nread > 0)
		{
			nwrite = fwrite(tmp, 20, nread, fp2);
			if(-1 == nwrite)
			{
				perror("write failed");
				break;
			}
			nread -= nwrite;
			tmp += nwrite*20;
		}
	}
	
	fclose(fp1);
	fclose(fp2);
	free(buf);

	return 0;
}
