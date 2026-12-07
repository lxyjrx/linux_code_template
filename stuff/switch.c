#include <stdio.h>
#include <stdbool.h>

static inline void clear_stdin_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int main(int argc, char const *argv[])
{
	int ret;
	//设计的时候必须要考虑如何退出while
	while(1)
	{
		unsigned char n;
		ret = scanf("%hhu", &n);
		if( 1 != ret )
		{
			printf("input fail!!!\n");
			clear_stdin_buffer();
			continue;
		}
			
		while(getchar() != '\n');

		switch(n)
		{
			case '1':
			case '5':
			case '6':
				printf("one or five or six\n");
				break;
			case '2':
				printf("two\n");
				break;
			case '3':
				printf("three\n");
				//goto error;
				break;
			default:
				printf("unknown\n");
		}

		//输入q就退出
		if (n == 'q')	//'q'<=>113
		{
			break;
		}
		printf("&n:%10p\n", &n);
	}
	//error:
		//printf("error, bye[%d]\n", __LINE__);

	return 0;
}
