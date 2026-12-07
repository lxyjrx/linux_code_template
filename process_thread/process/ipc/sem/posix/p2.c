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

#define SHMSIZE 2

int main(int argc, const char **argv)
{
    int shmid;
    char *addr;
    sem_t *data;
    sem_t *space;

    shmid = shmget(ftok(".", 0x1), SHMSIZE, IPC_CREAT | 0666);
    if (-1 == shmid)
    {
        perror("share memory creat");
        exit(1);
    }

    addr = shmat(shmid, NULL, 0);   //可读可写

    data = sem_open("/data", O_CREAT, 0666, 0);
    space = sem_open("/space", O_CREAT, 0666, 1);

    while(1)
    {
        //申请数据资源
        sem_wait(data);
        fprintf(stderr, "%c", *addr);  //stderr默认无缓冲
        
        //释放空间资源
        sem_post(space);
#if 1
        if (getchar() == 'q')
        {
            break;
        }
#endif 
    }
    shmdt(addr);

    return 0;
}