#include <stdio.h>
#include <string.h>

int main(int argc, char const *argv[])
{
	
	//文件IO编程
	FILE *fp = NULL;
	fp = fopen("a.txt", "r");

	int  j,k;
	fscanf(fp, "%d", &j);

	fclose(fp);
	printf("j= %d\n", j);

	char buf[100] = {0};
	snprintf(buf, 100, "%d", j);
	printf("%s\n", buf);

	sscanf(buf, "%d", &k);
	printf("k = %d\n", k);

	return 0;
}

