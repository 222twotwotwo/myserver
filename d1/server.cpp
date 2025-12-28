#include <sys/socket.h>   // 提供socket()、bind()、listen()、accept()函数
#include <arpa/inet.h>    // 提供sockaddr_in结构体、inet_addr()、inet_ntoa()函数
#include <cstring>        // 提供bzero()函数（内存清零）
#include <cstdio>         // 提供printf()函数（打印日志）
#include <unistd.h>       // 后续关闭文件描述符会用到
#define SOMAXCONN 128     // 定义最大监听队列长度（部分系统未默认定义，手动补充）


int main() {
    // 创建服务器Socket文件描述符
    int serv_sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // 定义服务器地址结构体（专用IPv4地址结构体，比通用结构体好用）
    struct sockaddr_in serv_addr;
    // 结构体内存清零：避免随机垃圾值导致奇怪错误（初学者必做！）
    bzero(&serv_addr, sizeof(serv_addr));

    // 设置服务器地址结构体的三个核心字段
    serv_addr.sin_family = AF_INET;  // 地址族：和socket()第一个参数一致（必须是AF_INET）
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // 本地回环IP（仅本机可访问，用于测试）
    serv_addr.sin_port = htons(8888);  // 端口号（1024以上，避免占用系统保留端口）

    // 绑定Socket与IP+端口（强制类型转换是固定写法）
    bind(serv_sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    // 监听端口：第二个参数是最大监听队列长度（128）
    listen(serv_sockfd, SOMAXCONN);

    // 定义客户端地址结构体：用于保存连接过来的客户端IP和端口
    struct sockaddr_in clnt_addr;
    // 定义客户端结构体长度（必须是socklen_t类型，固定要求）
    socklen_t clnt_addr_len = sizeof(clnt_addr);
    // 客户端结构体内存清零
    bzero(&clnt_addr, sizeof(clnt_addr));

    // 接受客户端连接（阻塞函数：没有客户端连接时，程序停在这里不动）
    int clnt_sockfd = accept(serv_sockfd, (struct sockaddr*)&clnt_addr, &clnt_addr_len);

    // 打印客户端信息：IP+端口（需要转换回人类能看懂的格式）
    printf("new client fd %d! IP: %s Port: %d\n", 
           clnt_sockfd, 
           inet_ntoa(clnt_addr.sin_addr),  // 二进制IP转字符串
           ntohs(clnt_addr.sin_port)       // 网络字节序端口转本机字节序
          );

    // 阻塞程序，保持连接（方便查看结果，初学者可加）
    while(1);
    return 0;
}