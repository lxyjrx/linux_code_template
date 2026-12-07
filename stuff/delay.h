#ifndef DELAY_H
#define DELAY_H

#include <time.h>
#include <errno.h>
#include <unistd.h>

/*
 * 延时 ms 毫秒
 * 返回 0 表示成功，-1 表示出错
 */
static inline int delay_ms(unsigned int ms)
{
    struct timespec req = {
        .tv_sec  = ms / 1000,
        .tv_nsec = (ms % 1000) * 1000000L
    };
    struct timespec rem;

    while (nanosleep(&req, &rem) != 0) {
        if (errno == EINTR) {
            req = rem;
        } else {
            return -1;
        }
    }
    return 0;
}

/*
 * 延时 us 微秒
 */
static inline int delay_us(unsigned int us)
{
    struct timespec req = {
        .tv_sec  = us / 1000000,
        .tv_nsec = (us % 1000000) * 1000L
    };
    struct timespec rem;

    while (nanosleep(&req, &rem) != 0) {
        if (errno == EINTR) {
            req = rem;
        } else {
            return -1;
        }
    }
    return 0;
}

/*
 * 延时 ns 纳秒
 */
static inline int delay_ns(unsigned int ns)
{
    struct timespec req = {
        .tv_sec  = ns / 1000000000L,
        .tv_nsec = ns % 1000000000L
    };
    struct timespec rem;

    while (nanosleep(&req, &rem) != 0) {
        if (errno == EINTR) {
            req = rem;
        } else {
            return -1;
        }
    }
    return 0;
}

/*
 * 宏接口 —— 成功返回 0，失败返回 -1
 * 注意：do { ... } while(0) 是 C 宏的最佳实践，
 * 避免在 if/for 等语句中展开时产生语法错误。
 */
#define DELAY_MS(x)   delay_ms(x)
#define DELAY_US(x)   delay_us(x)
#define DELAY_NS(x)   delay_ns(x)

#endif /* DELAY_H */
