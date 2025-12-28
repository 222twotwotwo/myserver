// 引入socket核心头文件
#include <sys/socket.h>
// 引入地址相关头文件
#include <arpa/inet.h>
// 引入字符串操作（bzero）
#include <cstring>
// 引入标准输入输出（printf）
#include <cstdio>
// 引入read/write/close函数
#include <unistd.h>
// 引入epoll核心头文件
#include <sys/epoll.h>
// 引入非阻塞socket设置所需头文件
#include <fcntl.h>
// 引入自定义错误处理函数
#include "errif.h"

// epoll最大监听事件数
#define MAX_EVENTS 1024

// 设置文件描述符为非阻塞模式
void setnonblocking(int fd) {
    int flag = fcntl(fd, F_GETFL, 0);
    errif(flag == -1, "fcntl get flag error");
    int ret = fcntl(fd, F_SETFL, flag | O_NONBLOCK);
    errif(ret == -1, "fcntl set nonblocking error");
}

// 处理客户端可读事件（Echo逻辑，适配ET非阻塞）
void handle_client_event(int clnt_sockfd) {
    char buf[1024];
    while (true) {
        bzero(&buf, sizeof(buf));
        ssize_t read_bytes = read(clnt_sockfd, buf, sizeof(buf));

        if (read_bytes > 0) {
            printf("收到客户端fd%d消息：%s\n", clnt_sockfd, buf);
            ssize_t write_bytes = write(clnt_sockfd, buf, sizeof(buf));
            errif(write_bytes == -1 && errno != EAGAIN && errno != EWOULDBLOCK, "socket write error");
        }
        else if (read_bytes == -1 && errno == EINTR) {
            continue;
        }
        else if (read_bytes == -1 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            break;
        }
        else if (read_bytes == 0) {
            printf("客户端fd%d已断开连接\n", clnt_sockfd);
            close(clnt_sockfd);
            break;
        }
        else {
            printf("客户端fd%d读取错误\n", clnt_sockfd);
            close(clnt_sockfd);
            errif(true, "socket read error");
        }
    }
}

int main() {
    // 1. 创建TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    errif(sockfd == -1, "socket create error");

    // 2. 初始化服务器地址结构体
    struct sockaddr_in serv_addr;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8888);

    // 3. 绑定IP和端口
    int bind_ret = bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    errif(bind_ret == -1, "socket bind error");

    // 4. 监听端口
    int listen_ret = listen(sockfd, SOMAXCONN);
    errif(listen_ret == -1, "socket listen error");
    printf("服务器启动成功，监听127.0.0.1:8888...\n");

    // 5. 初始化epoll
    int epfd = epoll_create1(0);
    errif(epfd == -1, "epoll create error");

    struct epoll_event events[MAX_EVENTS], ev;
    ev.events = EPOLLIN;
    ev.data.fd = sockfd;
    int epoll_ctl_ret = epoll_ctl(epfd, EPOLL_CTL_ADD, sockfd, &ev);
    errif(epoll_ctl_ret == -1, "epoll add sockfd error");

    // 6. epoll主事件循环
    while (true) {
        int nfds = epoll_wait(epfd, events, MAX_EVENTS, -1);
        errif(nfds == -1, "epoll wait error");

        for (int i = 0; i < nfds; ++i) {
            int cur_fd = events[i].data.fd;

            // 处理新客户端连接
            if (cur_fd == sockfd) {
                struct sockaddr_in clnt_addr;
                socklen_t clnt_addr_len = sizeof(clnt_addr);
                bzero(&clnt_addr, sizeof(clnt_addr));
                int clnt_sockfd = accept(sockfd, (struct sockaddr*)&clnt_addr, &clnt_addr_len);
                errif(clnt_sockfd == -1, "socket accept error");

                printf("新客户端连接：fd=%d, IP=%s, Port=%d\n",
                       clnt_sockfd, inet_ntoa(clnt_addr.sin_addr), ntohs(clnt_addr.sin_port));

                // 客户端Socket配置：非阻塞 + ET模式 + 添加到epoll
                setnonblocking(clnt_sockfd);
                ev.data.fd = clnt_sockfd;
                ev.events = EPOLLIN | EPOLLET;
                epoll_ctl_ret = epoll_ctl(epfd, EPOLL_CTL_ADD, clnt_sockfd, &ev);
                errif(epoll_ctl_ret == -1, "epoll add clnt_sockfd error");
            }
            // 处理客户端数据
            else if (events[i].events & EPOLLIN) {
                handle_client_event(cur_fd);
            }
        }
    }

    // 兜底关闭（实际死循环不会执行到）
    close(sockfd);
    close(epfd);
    return 0;
}