# 编译器：使用g++（C++编译器）
CC = g++
# 编译选项：-Wall显示所有警告，-g支持调试
CFLAGS = -Wall -g
# 要生成的可执行文件：server和client
TARGETS = server client

# 默认目标：输入make时，自动编译所有目标
all: $(TARGETS)

# 编译server：server.cpp → server可执行文件
server: server.cpp
	$(CC) $(CFLAGS) -o server server.cpp

# 编译client：client.cpp → client可执行文件
client: client.cpp
	$(CC) $(CFLAGS) -o client client.cpp

# 清理编译产物：输入make clean，删除server和client
clean:
	rm -f $(TARGETS)