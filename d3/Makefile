# 编译器
CC = g++
# 编译选项：-Wall显示所有警告，-g生成调试信息
CFLAGS = -Wall -g

# 目标：编译server和client
all: server client

# 编译服务器（依赖server.cpp和errif.h）
server: server.cpp errif.h
	$(CC) $(CFLAGS) -o server server.cpp

# 编译客户端（依赖client.cpp和errif.h）
client: client.cpp errif.h
	$(CC) $(CFLAGS) -o client client.cpp

# 清理编译产物
clean:
	rm -f server client