#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

#include <sys/types.h>
#include <dirent.h>

int main(int argc, const char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <dir>\n", argv[0]);
        return -1;
    }

    chdir(argv[1]);

    DIR *dp = opendir(argv[1]);
    if (dp == NULL)
    {
        perror("opendir() failed");
        exit(0);
    }

    struct dirent *ep;
    while(1)
    {
        ep = readdir(dp);
        if (ep == NULL)
        {
            break;
        }

        printf("%s - %d\n", ep->d_name, (int)ep->d_ino);
    };

    closedir(dp);
    
    return 0;
}
