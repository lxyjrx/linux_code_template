#ifndef DELAY_ABS_H
#define DELAY_ABS_H

#include <time.h>
#include <errno.h>
#include <assert.h>

/*
 * 绝对时间延时：从当前时刻起延时 ns 纳秒
 * 使用 CLOCK_MONOTONIC，不受系统时间调整影响
 * 返回 0 表示成功，-1 表示出错
 */
static inline int delay_ns_abs(unsigned long ns)
{
    struct timespec now, deadline;

    /* 1. 获取当前单调时间 */
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return -1;

    /* 2. 计算目标绝对时间点 */
    deadline.tv_sec  = now.tv_sec  + ns / 1000000000UL;
    deadline.tv_nsec = now.tv_nsec + (ns % 1000000000UL);

    /* 纳秒部分进位 */
    if (deadline.tv_nsec >= 1000000000L) {
        deadline.tv_sec  += 1;
        deadline.tv_nsec -= 1000000000L;
    }

    /* 3. 用绝对时间睡眠，EINTR 时内核会自动用剩余时间继续睡 */
    while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &deadline, NULL) != 0) {
        if (errno != EINTR)
            return -1;
    }
    return 0;
}

/*
 * 延时 ms 毫秒（绝对时间版）
 */
static inline int delay_ms_abs(unsigned int ms)
{
    return delay_ns_abs((unsigned long)ms * 1000000UL);
}

/*
 * 延时 us 微秒（绝对时间版）
 */
static inline int delay_us_abs(unsigned int us)
{
    return delay_ns_abs((unsigned long)us * 1000UL);
}

/* 宏接口 —— 调试阶段可加 assert 检查返回值 */
#define DELAY_MS_ABS(x)   delay_ms_abs(x)
#define DELAY_US_ABS(x)   delay_us_abs(x)
#define DELAY_NS_ABS(x)   delay_ns_abs(x)

/* 调试版：加断言，失败直接 abort */
#ifdef DELAY_ASSERT
#undef  DELAY_MS_ABS
#undef  DELAY_US_ABS
#undef  DELAY_NS_ABS
#define DELAY_MS_ABS(x)   do { int _r = delay_ms_abs(x);  assert(_r == 0); } while (0)
#define DELAY_US_ABS(x)   do { int _r = delay_us_abs(x);  assert(_r == 0); } while (0)
#define DELAY_NS_ABS(x)   do { int _r = delay_ns_abs(x);  assert(_r == 0); } while (0)
#endif

#endif /* DELAY_ABS_H */
