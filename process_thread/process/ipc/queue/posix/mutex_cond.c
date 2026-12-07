#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MSG_SIZE 256
#define MAX_MSGS 10

/* 共享的消息队列（简化为单槽，生产一个消费一个） */
typedef struct {
    char buffer[MAX_MSGS][MSG_SIZE];  /* 环形缓冲区 */
    int tail;                          /* 写位置 */
    int head;                          /* 读位置 */
    int count;                         /* 当前消息数 */
    pthread_mutex_t mutex;             /* 保护共享数据 */
    pthread_cond_t  not_empty;         /* 队列非空通知消费者 */
    pthread_cond_t  not_full;          /* 队列未满通知生产者 */
} MessageQueue;

MessageQueue mq;

/* 生产者线程 */
void *producer(void *arg)
{
    int id = *(int *)arg;
    for (int i = 0; i < 5; i++) {
        char msg[MSG_SIZE];
        snprintf(msg, MSG_SIZE, "Producer-%d: message %d", id, i);

        pthread_mutex_lock(&mq.mutex);

        /* 队列满则等待 */
        while (mq.count == MAX_MSGS) {
            pthread_cond_wait(&mq.not_full, &mq.mutex);
        }

        /* 放入消息 */
        strncpy(mq.buffer[mq.tail], msg, MSG_SIZE);
        mq.tail = (mq.tail + 1) % MAX_MSGS;
        mq.count++;
        printf("[P%d] 发送: %s\n", id, msg);

        /* 通知消费者：队列非空 */
        pthread_cond_signal(&mq.not_empty);

        pthread_mutex_unlock(&mq.mutex);
        usleep(100000);  /* 模拟生产耗时 */
    }
    return NULL;
}

/* 消费者线程 */
void *consumer(void *arg)
{
    for (int i = 0; i < 10; i++) {  /* 共消费10条 */
        pthread_mutex_lock(&mq.mutex);

        /* 队列空则等待 */
        while (mq.count == 0) {
            pthread_cond_wait(&mq.not_empty, &mq.mutex);
        }

        /* 取出消息 */
        char msg[MSG_SIZE];
        strncpy(msg, mq.buffer[mq.head], MSG_SIZE);
        mq.head = (mq.head + 1) % MAX_MSGS;
        mq.count--;
        printf("  [C] 收到: %s\n", msg);

        /* 通知生产者：队列未满 */
        pthread_cond_signal(&mq.not_full);  //单播

        pthread_mutex_unlock(&mq.mutex);
        usleep(200000);  /* 模拟消费耗时 */
    }
    return NULL;
}

int main(void)
{
    /* 初始化 */
    mq.tail = mq.head = mq.count = 0;
    pthread_mutex_init(&mq.mutex, NULL);
    pthread_cond_init(&mq.not_empty, NULL);
    pthread_cond_init(&mq.not_full, NULL);

    /* 创建线程 */
    pthread_t prod1, prod2, cons;
    int id1 = 1, id2 = 2;
    pthread_create(&prod1, NULL, producer, &id1);
    pthread_create(&prod2, NULL, producer, &id2);
    pthread_create(&cons, NULL, consumer, NULL);

    /* 等待结束 */
    pthread_join(prod1, NULL);
    pthread_join(prod2, NULL);
    pthread_join(cons, NULL);

    /* 清理 */
    pthread_mutex_destroy(&mq.mutex);
    pthread_cond_destroy(&mq.not_empty);
    pthread_cond_destroy(&mq.not_full);

    printf("所有消息处理完毕\n");
    
    return 0;
}