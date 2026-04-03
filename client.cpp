#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sock, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        cout << "连接失败！请先启动服务端！" << endl;
        return -1;
    }

    string msg;
    char buffer[1024] = {0};
    while (true) {
        cout << "请输入消息：";
        getline(cin, msg);
        send(sock, msg.c_str(), msg.size(), 0);
        read(sock, buffer, 1024);
        cout << "服务器回复：" << buffer << endl;
        memset(buffer, 0, 1024);
    }

    close(sock);
    return 0;
}
