#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "delay.h"
#include "delay_abs.h"

#define BARE_METAL  0   //裸机系统
#define DELAY_ABS   1   //绝对延时
#define DELAY_REL   0   //相对延时

static void get_local_time_new(void);
static void get_local_time(void);
static void get_local_time_new2(void);
static inline long string_to_long(const char *str);

int main(int argc, char **argv)
{
    struct timespec start, end;
    long delay_time;
    
    if (argc != 2)
    {
        printf("too few argument!!!\n");
        printf("Usage: %s <delay time>\n", argv[0]);

        return -1;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);

    /* 被测代码 */
#if BARE_METAL

#define LOOP_COUNT_PER_MS   925000  //3700MHz
    
    volatile int i,j;
    for(i=0; i<1000; i++)
    {
        //delay 1ms
        for(j=0; j < LOOP_COUNT_PER_MS; j++)
        {
            ;
        }
    }
#else
    if(NULL == argv[1])
    {
        return 0;
    }
    else
    {
        delay_time = string_to_long(argv[1]);
    }
    
    #if DELAY_REL
    if (DELAY_MS(delay_time) != 0) 
    {
        perror("delay_ms");
    }
    #elif DELAY_ABS
    if(DELAY_MS_ABS(delay_time) != 0)
    {
        perror("delay ms abs");
    }
    #endif  
#endif
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    //计算测试代码耗时
    double secs = (end.tv_sec - start.tv_sec)
            + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("cost time = %lfs\n", secs);
    
    //获取本地时间，两种方式
    get_local_time();
    get_local_time_new();
    get_local_time_new2();
    return 0;
}


////////////////////获取本地时间////////////////////
static void get_local_time_new(void)
{
    struct timespec ts;
    
    //获取系统日历时间,即墙上时间
    if (clock_gettime(CLOCK_REALTIME, &ts) != 0) 
    {
        perror("clock_gettime");
        return;
    }
    
    struct tm tm_buf;
    char buf[64];
    
    //转成本地时间
    localtime_r(&ts.tv_sec, &tm_buf);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm_buf);
    unsigned long ms = ts.tv_nsec/1000000L;

    printf("本地时间: %s.%03ld\n", buf, ms);
}

static void get_local_time(void)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    struct tm record;
    struct tm *p = &record;

    memcpy(p, t, sizeof(struct tm));

    printf("%04d-%02d-%02d %02d:%02d:%02d\n",
    p->tm_year + 1900,
    p->tm_mon + 1,
    p->tm_mday,
    p->tm_hour,
    p->tm_min,
    p->tm_sec);
}

static void get_local_time_new2(void)
{
    time_t now;
    char buf[64];

    now = time(NULL);
    ctime_r(&now, buf); //转成本地时间字符串

    printf("本地时间: %s\n", buf);
}

static inline long string_to_long(const char *str)
{
    long val;
    char *endptr = NULL;

    // ① 转换前必须清零 errno（标准库不会帮你清）
        errno = 0;

    val = strtol(str, &endptr, 10); //转成十进制整数

        // ② 先查 errno —— 判断溢出
        if (errno == ERANGE)
    {
        if (LONG_MAX == val)
        {   // 正向溢出
                printf("overflow\n");
        }
        else
        {
                // 负向溢出
                printf("underflow\n");
        }
        return -1;
    }
        // ③ 再查 endptr —— 判断转换是否发生
        if (endptr == str)
    {
            printf("转换失败：没有识别到任何数字\n");
            return -1;
        }

        // ④ 可选：检查尾部残留字符
        if (*endptr != '\0')
    {
            printf("警告：尾部有多余字符 \"%s\"\n", endptr);
        }

    return val;
}
