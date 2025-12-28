#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
#include <cstdio>
#include <unistd.h>
#include "errif.h"  // 引入自定义错误处理函数

int main() {
    // 步骤1：创建TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    errif(sockfd == -1, "socket create error");

    // 步骤2：初始化服务器地址结构体（要连接的服务器地址）
    struct sockaddr_in serv_addr;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8888);

    // 步骤3：连接服务器（带错误处理）
    int connect_ret = connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    errif(connect_ret == -1, "socket connect error");
    printf("连接服务器127.0.0.1:8888成功！请输入消息（Ctrl+C退出）：\n");

    // 步骤4：循环发送/接收消息
    while (true) {
        char buf[1024];
        bzero(&buf, sizeof(buf));
        // 从键盘读取输入（scanf遇空格截断，新手先这样用）
        scanf("%s", buf);
        
        // 发送消息到服务器
        ssize_t write_bytes = write(sockfd, buf, sizeof(buf));
        if (write_bytes == -1) {  // 发送失败（比如服务器已断开）
            printf("服务器已断开，无法发送消息！\n");
            break;
        }

        // 清空缓冲区，准备接收服务器echo
        bzero(&buf, sizeof(buf));
        // 读取服务器返回的消息
        ssize_t read_bytes = read(sockfd, buf, sizeof(buf));
        
        if (read_bytes > 0) {     // 接收成功
            printf("服务器返回：%s\n", buf);
        } else if (read_bytes == 0) {  // 服务器关闭连接
            printf("服务器已断开连接！\n");
            break;
        } else if (read_bytes == -1) { // 接收错误
            close(sockfd);
            errif(true, "socket read error");
        }
    }

    // 步骤5：关闭客户端socket
    close(sockfd);
    return 0;
}