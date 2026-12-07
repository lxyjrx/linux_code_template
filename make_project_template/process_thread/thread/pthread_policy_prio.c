#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <errno.h>

#include <pthread.h>
#include <signal.h>


//线程调度策略(FIFO、RR、OTHER)和优先级示例


pthread_t tid1, tid2, tid3;

/*线程A收到SIGINT就取消所有子线程，然后退出*/
void f(int sig)
{
    printf("receive sig:%d, tid = %d\n", sig, (int)gettid());

    pthread_cancel(tid2);
    pthread_cancel(tid3);

    pthread_exit(NULL);
}

//线程例程
void *routine(void *arg)
{
    
    volatile unsigned long long counter = 0; // volatile 防止编译器优化掉空循环
#if 0
    if (*(char *)arg == 'A')
    {
        nice(-10);
    }
    else if (*(char *)arg == 'B')
    {
        nice(10);
    }
#endif
    
    printf("kernel tid = %d\n", (int)gettid());
#if 1
    if (*(char *)arg == 'A')    //线程A注册信号处理函数
    {
        signal(SIGINT, f);
    }
#endif

    while(1)
    {
        counter++;
        if (counter % 1000000000ULL == 0) 
        {
             fprintf(stderr, "Thread %s: %llu\n", (char*)arg, counter);
        }
        //fprintf(stderr, "%c", *(char *)arg);
    }

    pthread_exit(NULL);
}

int main(int argc, const char **argv)
{
    pthread_attr_t attr1;
    pthread_attr_t attr2;
    struct sched_param param1;
    struct sched_param param2;

    pthread_attr_init(&attr1);
    pthread_attr_init(&attr2);

    pthread_attr_setinheritsched(&attr1, PTHREAD_EXPLICIT_SCHED);   //使用属性变量的调度策略
    pthread_attr_setinheritsched(&attr2, PTHREAD_EXPLICIT_SCHED);   //使用属性变量的调度策略

    pthread_attr_setschedpolicy(&attr1, SCHED_FIFO);    //FIFO策略
    pthread_attr_setschedpolicy(&attr2, SCHED_RR);      //RR策略

    param1.sched_priority = 3;
    pthread_attr_setschedparam(&attr1, &param1);    //设置实时优先级
    param2.sched_priority = 1;
    pthread_attr_setschedparam(&attr2, &param2);    //设置实时优先级
    
    pthread_create(&tid1, &attr1, routine, "A");
    pthread_create(&tid2, &attr2, routine, "B");
    
    pthread_create(&tid3, NULL, routine,   "C");

    printf("PID: %d, tid = %d\n", getpid(), (int)gettid());
    getchar();

    pthread_exit(NULL);
}