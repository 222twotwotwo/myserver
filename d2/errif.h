#ifndef ERRIF_H  // 防止头文件重复包含（C++通用写法）
#define ERRIF_H

#include <stdio.h>   // perror函数需要
#include <stdlib.h>  // exit函数需要
#include <errno.h>   // errno变量需要

// 错误处理函数：condition为true时，打印错误信息并退出程序
// errmsg：自定义错误提示（比如"socket create error"）
void errif(bool condition, const char *errmsg) {
    if (condition) {
        // perror：打印errmsg + 系统错误描述（基于errno）
        perror(errmsg);
        // EXIT_FAILURE：标准退出码，表示程序异常退出
        exit(EXIT_FAILURE);
    }
}

#endif