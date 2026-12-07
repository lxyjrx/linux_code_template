/* mq_posix_sender.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <unistd.h>

#define MQ_NAME "/posix_mq_demo"

int main(void)
{
    struct mq_attr attr = {
        .mq_flags   = 0,
        .mq_maxmsg  = 10,
        .mq_msgsize = 256,
        .mq_curmsgs = 0
    };

    mqd_t mq = mq_open(MQ_NAME, O_CREAT | O_WRONLY, 0666, &attr);
    if (mq == (mqd_t)-1) 
    { 
        perror("mq_open"); 
        exit(1); 
    }

    const char *msg = "Hello from POSIX sender";
    if (mq_send(mq, msg, strlen(msg) + 1, 0) == -1) 
    {
        perror("mq_send");
        exit(1);
    }

    printf("已发送消息\n");

    getchar();
    
    mq_close(mq);
    mq_unlink(MQ_NAME);

    return 0;
}