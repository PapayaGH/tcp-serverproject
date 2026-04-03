# C++ 高并发TCP服务器
基于 Linux 环境使用 C++ 开发的高并发 TCP 服务端项目

## 技术栈
- C++
- Linux Socket 网络编程
- TCP/IP 协议
- 多线程并发处理

## 功能介绍
- 支持多客户端同时连接
- 服务端消息接收与响应
- 多线程处理并发请求
- 连接管理与异常处理

## 编译运行
```bash
# 编译服务端
g++ server.cpp -o server -pthread

# 编译客户端
g++ client.cpp -o client

# 运行
./server
./client
