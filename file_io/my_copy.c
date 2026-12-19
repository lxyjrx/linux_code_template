#include <stdio.h>
#include <errno.h>
#include <string.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSIZE 150

int main(int argc, const char **argv)
{
    int fd1,fd2;
    int nread,nwrite;
    char buf[BUFSIZE] = {0};
    char *tmp = NULL;
    off_t ret;

    if(argc < 3)
    {
        printf("Usage: %s <file to copy> <new filename>\n", argv[0]);
        return -1;
    }

    fd1 = open(argv[1], O_RDWR);
    if(-1 == fd1)
    {
        perror("open failed");
        return -1;
    }

    fd2 = open(argv[2], O_WRONLY|O_CREAT|O_TRUNC, 0666);
    if(-1 == fd2)
    {
        perror("open failed");
        return -1;
    }

    while(1)
    {
        nread = read(fd1, buf, BUFSIZE);
        if(-1 == nread)         //读取过程出错就报错退出
        {
            perror("read failed");
            break;
        }
        else if(0 == nread)     //读取完毕正常退出
        {
            printf("copy finished\n");
            break;
        }

        /* 读取当前已复制的数据量 */
        ret = lseek(fd1, 0, SEEK_CUR);
        printf("current offset: %d\n", (int)ret);

        tmp = buf;
        while(nread > 0)
        {
            nwrite = write(fd2, tmp, nread);
            if(-1 == nwrite)    //写入过程出错就报错退出
            {
                perror("write failed");
                break;
            }
            nread -= nwrite;    //累计剩余待写入量
            tmp += nwrite;      //偏移拷贝位置
        }
    }

    //ret指返回的新文件位置偏移量，这个操作用来统计文件大小
    ret = lseek(fd2, 0, SEEK_END);  
    printf("size of [%s]: %d\n", argv[2], (int)ret);
    
    close(fd1);
    close(fd2);

    return 0;
}
