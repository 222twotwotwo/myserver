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
// 引入自定义错误处理函数
#include "errif.h"

int main() {
    // 步骤1：创建TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    // 错误处理：socket创建失败（返回-1）
    errif(sockfd == -1, "socket create error");

    // 步骤2：初始化服务器地址结构体
    struct sockaddr_in serv_addr;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;                // IPv4
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // 本地IP
    serv_addr.sin_port = htons(8888);              // 端口（转网络字节序）

    // 步骤3：绑定socket到IP+端口（带错误处理）
    int bind_ret = bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    errif(bind_ret == -1, "socket bind error");

    // 步骤4：监听端口（带错误处理）
    int listen_ret = listen(sockfd, SOMAXCONN);
    errif(listen_ret == -1, "socket listen error");
    printf("服务器启动成功，监听127.0.0.1:8888...\n");

    // 步骤5：接受客户端连接（阻塞）
    struct sockaddr_in clnt_addr;
    socklen_t clnt_addr_len = sizeof(clnt_addr);
    bzero(&clnt_addr, sizeof(clnt_addr));
    int clnt_sockfd = accept(sockfd, (struct sockaddr*)&clnt_addr, &clnt_addr_len);
    errif(clnt_sockfd == -1, "socket accept error");
    // 打印客户端信息（转成可读格式）
    printf("新客户端连接：fd=%d, IP=%s, Port=%d\n", 
           clnt_sockfd, inet_ntoa(clnt_addr.sin_addr), ntohs(clnt_addr.sin_port));

    // 步骤6：echo逻辑（循环读写）
    while (true) {
        char buf[1024];          // 数据缓冲区（存客户端消息）
        bzero(&buf, sizeof(buf));// 清空缓冲区
        // 从客户端fd读取数据到缓冲区
        ssize_t read_bytes = read(clnt_sockfd, buf, sizeof(buf));
        
        if (read_bytes > 0) {    // 读取成功
            printf("收到客户端fd%d消息：%s\n", clnt_sockfd, buf);
            // 把缓冲区数据写回客户端（原样返回）
            write(clnt_sockfd, buf, sizeof(buf));
        } else if (read_bytes == 0) {  // 客户端关闭连接（EOF）
            printf("客户端fd%d已断开连接\n", clnt_sockfd);
            close(clnt_sockfd);        // 关闭客户端fd（关键！）
            break;                     // 退出循环，服务器也退出（当前仅支持单客户端）
        } else if (read_bytes == -1) { // 读取错误
            close(clnt_sockfd);        // 先关闭fd
            errif(true, "socket read error");  // 打印错误并退出
        }
    }

    // 步骤7：关闭服务器socket（理论上到这步才会执行）
    close(sockfd);
    return 0;
}