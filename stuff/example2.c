#include <stdio.h>
#include <string.h>

//清空标准输入的缓冲区
static inline void clear_input_buffer(void)
{
    int c;
    while((c = getchar()) != '\n' && c != EOF)
        ;
}

int main()
{
    char input[100]; // 定义一个字符数组来存储用户输入

    printf("程序已进入死循环，请输入 '1234' 退出：\n");

    while (1)
    { 
        // 1. 安全地读取一行输入
        printf("请输入: ");
        fgets(input, sizeof(input), stdin); 

        // 2. 去除 fgets 读入的换行符 '\n'
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n')
        {
            input[len - 1] = '\0';
        }

        // 3. 比较字符串，如果相等就退出循环
        if (strcmp(input, "1234") == 0) 
        {
            printf("检测到 '1234'，成功退出循环！\n");
            break; 
        }
    }

    return 0;
}