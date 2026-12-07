/* mq_posix_receiver.c */
#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>

#define MQ_NAME "/posix_mq_demo"
#define BUF_SIZE 256

int main(void)
{
    mqd_t mq = mq_open(MQ_NAME, O_RDONLY);
    if (mq == (mqd_t)-1) 
    { 
        perror("mq_open"); 
        exit(1); 
    }

    char buf[BUF_SIZE];
    unsigned prio = 0;
    
    ssize_t n = mq_receive(mq, buf, BUF_SIZE, &prio);
    if (n == -1) 
    { 
        perror("mq_receive"); 
        exit(1); 
    }

    printf("收到消息 [%u]: %s\n", prio, buf);

    mq_close(mq);

    return 0;
}