#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <sys/shm.h>
#include <semaphore.h>

//共享内存搭配posix有名信号量实现进程间通信

#define SHMSIZE 2

int main(int argc, const char **argv)
{
    int shmid;
    char *addr;
    sem_t *data;
    sem_t *space;

    shmid = shmget(ftok(".", 0x1), SHMSIZE, IPC_CREAT|0666);
    if (-1 == shmid)
    {
        perror("share memory creat");
        exit(1);
    }

    addr = shmat(shmid, NULL, 0);   //可读可写

    char *msg = "0123456789";

    data  = sem_open("/data", O_CREAT, 0666, 0);
    space = sem_open("/space", O_CREAT, 0666, 1);

    int i = 0;
    while(1)
    {
        //申请空间资源
        sem_wait(space);

        memcpy(addr, msg+i, 1);
        i = (i+1) % 10;

        //释放数据资源
        sem_post(data);
#if 1
        if (getchar() == 'q')
        {
            break;
        }
#endif
    }

    sem_close(data);
    sem_close(space);

    sem_unlink("/data");
    sem_unlink("/space");

    shmdt(addr);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}
