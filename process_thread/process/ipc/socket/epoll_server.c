#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/epoll.h>
#include <fcntl.h>
#include <errno.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>

#define SOCK_PATH "/tmp/epoll_uds.sock"
#define MAX_EVENTS 64

int lfd, epfd;

void f(int sig)
{
    close(lfd);
    close(epfd);
    unlink(SOCK_PATH);

    exit(0);
}

// 设置文件描述符为非阻塞
void set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

int main(void) 
{
    int nfds;
    struct sockaddr_un serv_addr;
    struct epoll_event ev, events[MAX_EVENTS];

    signal(SIGINT, f);

    // 1. 创建 UDS 监听套接字
    if ((lfd = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    unlink(SOCK_PATH);
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sun_family = AF_UNIX;
    strncpy(serv_addr.sun_path, SOCK_PATH, sizeof(serv_addr.sun_path) - 1);

    bind(lfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(lfd, 128);

    // 2. 创建 epoll 实例
    if ((epfd = epoll_create1(0)) == -1) {
        perror("epoll_create1");
        exit(EXIT_FAILURE);
    }

    // 3. 将监听 lfd 加入 epoll (监听 fd 通常使用 LT 模式即可)
    ev.events = EPOLLIN; 
    ev.data.fd = lfd;
    epoll_ctl(epfd, EPOLL_CTL_ADD, lfd, &ev);

    printf("UDS Epoll Server running...\n");

    // 4. 事件循环
    while (1) {
        // 阻塞等待事件发生，超时 1000ms
        nfds = epoll_wait(epfd, events, MAX_EVENTS, 1000);
        
        for (int i = 0; i < nfds; i++) {
            int curr_fd = events[i].data.fd;

            // 场景 A：监听 fd 就绪，处理新连接
            if (curr_fd == lfd) {
                while (1) { // 循环 accept 处理所有积压连接
                    int cfd = accept(lfd, NULL, NULL);
                    if (cfd == -1) {
                        if (errno == EAGAIN || errno == EWOULDBLOCK) break; // 没有更多连接
                        perror("accept");
                        break;
                    }
                    
                    // 关键：新连接的 cfd 必须设为非阻塞，并加入 epoll (使用 ET 模式)
                    set_nonblocking(cfd);
                    ev.events = EPOLLIN | EPOLLET; 
                    ev.data.fd = cfd;
                    epoll_ctl(epfd, EPOLL_CTL_ADD, cfd, &ev);
                    printf("New client connected, fd: %d\n", cfd);
                }
            } 
            // 场景 B：通信 fd 就绪，处理数据读写
            else {
                if (events[i].events & EPOLLIN) {
                    char buf[1024];
                    ssize_t n;
                    // ET 模式下，必须循环读取直到返回 EAGAIN
                    while (1) {
                        n = read(curr_fd, buf, sizeof(buf));
                        if (n == -1) {
                            if (errno == EAGAIN || errno == EWOULDBLOCK) break; // 数据读完
                            perror("read");
                            close(curr_fd);
                            epoll_ctl(epfd, EPOLL_CTL_DEL, curr_fd, NULL);
                            break;
                        } else if (n == 0) {
                            // 客户端关闭连接
                            printf("Client fd %d closed.\n", curr_fd);
                            close(curr_fd);
                            epoll_ctl(epfd, EPOLL_CTL_DEL, curr_fd, NULL);
                            break;
                        }
                        
                        // 处理数据 (此处以回显为例)
                        write(curr_fd, buf, n);
                    }
                }
            }
        }
    }

    close(lfd);
    close(epfd);
    unlink(SOCK_PATH);
    return EXIT_SUCCESS;
}