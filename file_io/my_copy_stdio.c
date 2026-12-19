#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

//拷贝纯二进制文本

#define DATA_BLOCK_NUM	5
#define DATA_BLOCK_SIZE	20

int main(int argc, char **argv)
{
	int nread, nwrite;	//表示数据块大小

	if (argc < 3)
	{
		fprintf(stderr, "Usage: %s <file to copy> <newfile>\n", argv[0]);
		exit(1);
	}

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
		long begin = ftell(fp1);	//读取前 获取文件当前位置
		nread = fread(buf, DATA_BLOCK_SIZE, DATA_BLOCK_NUM, fp1);
		if(nread < DATA_BLOCK_NUM)	//hits the end
		{
			if (feof(fp1))	//到达文件末尾
			{
				long end = ftell(fp1);	//读取结束后发现已读的块数量不足5块就再获取位置
				fwrite(buf, end-begin, 1, fp2);	//将剩余数据打包成最后一块写入
				printf("copy finished\n");
				break;
			}
			else
			{
				fprintf(stderr, "%s", "read error");
				break;
			}			
		}
		
		nwrite = fwrite(tmp, DATA_BLOCK_SIZE, nread, fp2);
		if(nwrite < nread)
		{
			perror("write error");
			break;
		}
	}
	
	fclose(fp1);
	fclose(fp2);
	free(buf);

	return 0;
}
