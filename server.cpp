#include <iostream>
#include <thread>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

using namespace std;

void handleClient(int clientSocket) {
    char buffer[1024] = {0};
    while (true) {
        ssize_t valRead = read(clientSocket, buffer, 1024);
        if (valRead <= 0) break;

        cout << "客户端消息：" << buffer << endl;
        string response = "服务器已收到：";
        response += buffer;
        send(clientSocket, response.c_str(), response.size(), 0);
        memset(buffer, 0, 1024);
    }
    close(clientSocket);
}

int main() {
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    bind(serverFd, (sockaddr*)&address, sizeof(address));
    listen(serverFd, 5);

    cout << "Linux 服务器启动，监听 8080 端口..." << endl;

    while (true) {
        sockaddr_in clientAddress{};
        socklen_t clientLen = sizeof(clientAddress);
        int clientSocket = accept(serverFd, (sockaddr*)&clientAddress, &clientLen);

        cout << "新客户端连接！" << endl;
        thread t(handleClient, clientSocket);
        t.detach();
    }

    close(serverFd);
    return 0;
}
