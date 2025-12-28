#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
#include <cstdio>
#include <unistd.h>

int main() {
    // 步骤1：创建客户端Socket文件描述符（和服务器完全一样）
    int clnt_sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // 步骤2：初始化服务器地址结构体（客户端需要知道“连接谁”）
    struct sockaddr_in serv_addr;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    // 服务器的IP（必须和服务器一致，这里是本地回环IP）
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    // 服务器的端口（必须和服务器一致，8888）
    serv_addr.sin_port = htons(8888);

    // 步骤3：主动连接服务器（connect()函数）
    connect(clnt_sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    // 连接成功提示
    printf("connect to server successfully!\n");

    // 阻塞程序，保持连接
    while(1);
    return 0;
}