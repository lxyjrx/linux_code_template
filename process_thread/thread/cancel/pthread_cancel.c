#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <errno.h>

#include <pthread.h>

//线程取消以及死锁解决示例
//pthread_cleanup_push\pop

pthread_mutex_t m;

void handler(void *)
{
    pthread_mutex_unlock(&m);
}

void *routine(void *arg)
{
    //pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);    //是否可以取消
    //pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);   //什么时候取消

    volatile unsigned long long i, j;
    volatile long double f1, f2;

    printf("TID: %d\n", (int)gettid());

    pthread_cleanup_push(handler, NULL);
    pthread_mutex_lock(&m);
    
    sleep(10);
    for (i=0; i<10000; ++i)
    {
        for (j=0; j<100000; ++j)
        {
            f1 = f2;
        }
    }
    pthread_mutex_unlock(&m);
    pthread_cleanup_pop(0); //不执行f 并 删除f

    pthread_exit(NULL);
}

int main(int argc, const char **argv)
{
    pthread_t tid;

    printf("PID: [%d]\n", (int)getpid());

    pthread_mutex_init(&m, NULL);

    pthread_create(&tid, NULL, routine, NULL);
    
    sleep(5);
    pthread_cancel(tid);

    int ret = pthread_join(tid, NULL);
    if (0 == ret)
    {
        printf("Thread joined successfully\n");
    }
    else
    {
        perror("Thread join failed!!!");
    }

    pthread_mutex_lock(&m);
    printf("[%u]\n", (unsigned)pthread_self());
    pthread_mutex_unlock(&m);
    
    pthread_exit(NULL);
}