/* shm_posix_reader.c */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#define SHM_NAME "/posix_shm_demo"
#define SHM_SIZE 256

int main(void)
{
    int fd = shm_open(SHM_NAME, O_RDONLY, 0666);
    if (fd == -1) 
    { 
        perror("shm_open"); 
        exit(1);
    }

    char *addr = mmap(NULL, SHM_SIZE, PROT_READ, MAP_SHARED, fd, 0);
    if (addr == MAP_FAILED) 
    { 
        perror("mmap"); 
        exit(1); 
    }

    close(fd);  

    printf("读到共享内存内容: %s\n", addr);

    munmap(addr, SHM_SIZE);

    return 0;
}