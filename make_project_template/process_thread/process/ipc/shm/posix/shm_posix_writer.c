/* shm_posix_writer.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#define SHM_NAME "/posix_shm_demo"
#define SHM_SIZE 256

int main(void)
{
	int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);

	if (fd == -1) 
	{
		perror("shm_open"); 
		exit(1); 
	}

	if (ftruncate(fd, SHM_SIZE) == -1) 
	{ 
		perror("ftruncate"); 
		exit(1); 
	}

	char *addr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (addr == MAP_FAILED) 
	{ 
		perror("mmap"); 
		exit(1); 
	}

	close(fd);  /* fd 可关，映射仍然有效 */

	sprintf(addr, "Hello from POSIX writer, pid=%d", getpid());
	printf("已写入共享内存，按回车退出...\n");
	getchar();

	munmap(addr, SHM_SIZE);
	shm_unlink(SHM_NAME);

	return 0;
}