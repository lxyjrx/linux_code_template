#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <sys/shm.h>
#include <sys/sem.h>

#define SHMSIZE 2

#define SPACE   1    //空间资源
#define DATA    0    //数据资源

union semun 
{
    int              val;    /* Value for SETVAL */
    struct semid_ds *buf;    /* Buffer for IPC_STAT, IPC_SET */
    unsigned short  *array;  /* Array for GETALL, SETALL */
    struct seminfo  *__buf;  /* Buffer for IPC_INFO
                                           (Linux-specific) */
};

void seminit(int semid, int semnum, int val)
{
    union semun a;

    a.val = val;
    semctl(semid, semnum, SETVAL, a);
}

//p操作
void sem_p(int semid, int semnum)
{
    struct sembuf a[1];
    a[0].sem_num = semnum;
    a[0].sem_op = -1;
    a[0].sem_flg = 0;

    semop(semid, a, 1);
}

//V操作
void sem_v(int semid, int semnum)
{
    struct sembuf a[1];
    a[0].sem_num = semnum;
    a[0].sem_op = 1;
    a[0].sem_flg = 0;

    semop(semid, a, 1);
}

int main(int argc, const char **argv)
{
    int shmid;
    int semid;
    char *addr;

    shmid = shmget(ftok(".", 0x1), SHMSIZE, IPC_CREAT | 0666);
    if (-1 == shmid)
    {
        perror("share memory creat");
        exit(1);
    }

    addr = shmat(shmid, NULL, 0);   //可读可写

    semid = semget(ftok(".", 0x2), 2, IPC_CREAT|IPC_EXCL|0666);
    if (semid > 0)
    {
        seminit(semid, DATA,  0);
        seminit(semid, SPACE, 1);
    }
    else
    {
        semid = semget(ftok(".", 0x2), 2, 0666);
    }

    while(1)
    {
        //申请数据资源
        sem_p(semid, DATA);
        fprintf(stderr, "%c", *addr);  //stderr默认无缓冲
        
        //释放空间资源
        sem_v(semid, SPACE);

        if (getchar() == 'q')
        {
            break;
        }
    }

    shmdt(addr);

    return 0;
}