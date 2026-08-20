// 选型说明：本程序选择 TCP（Windows 用 Winsock2，Linux 用 POSIX socket）
// 学习阶段用 TCP 直连；生产环境对外接口一般用 HTTP
// 编译：Windows 需链接 ws2_32
#include <chrono>
#include <cstring>
#include <print>
#include <string>
#include <thread>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
using SocketHandle = SOCKET;
inline bool initNetwork() {
    WSADATA wsaData;
    return WSAStartup(MAKEWORD(2, 2), &wsaData) == 0;
}
inline void cleanupNetwork() { WSACleanup(); }
inline void closeSocket(SocketHandle handle) { closesocket(handle); }
inline bool isInvalid(SocketHandle handle) { return handle == INVALID_SOCKET; }
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
using SocketHandle = int;
inline bool initNetwork() { return true; } // POSIX 无需初始化
inline void cleanupNetwork() {}
inline void closeSocket(SocketHandle handle) { ::close(handle); }
inline bool isInvalid(SocketHandle handle) { return handle < 0; }
#endif

namespace {
constexpr int kPort = 8080;
constexpr const char* kHost = "127.0.0.1"; // 单机测试仅监听回环地址，多机测试可监听 0.0.0.0
constexpr const char* kUsername = "cqx0001";

void runServer() {
    if (!initNetwork()) {
        std::println("服务端启动失败：网络初始化出错");
        return;
    }

    SocketHandle listenSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (isInvalid(listenSocket)) {
        std::println("服务端启动失败：无法创建 socket");
        cleanupNetwork();
        return;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(kPort);

    if (bind(listenSocket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::println("服务端启动失败：端口 {} 绑定失败（可能被占用）", kPort);
        closeSocket(listenSocket);
        cleanupNetwork();
        return;
    }
    if (listen(listenSocket, 1) < 0) {
        std::println("服务端启动失败：listen 出错");
        closeSocket(listenSocket);
        cleanupNetwork();
        return;
    }
    std::println("服务端已启动，监听端口 {} ...", kPort);

    SocketHandle clientSocket = accept(listenSocket, nullptr, nullptr);
    if (isInvalid(clientSocket)) {
        std::println("服务端错误：accept 失败");
        closeSocket(listenSocket);
        cleanupNetwork();
        return;
    }

    char buffer[1024];
    int received =
        static_cast<int>(recv(clientSocket, buffer, sizeof(buffer) - 1, 0));
    if (received > 0) {
        buffer[received] = '\0';
        std::println("服务端收到账号名：{}", std::string_view(buffer, received));
    }

    const char* reply = "Hello World!";
    send(clientSocket, reply, static_cast<int>(std::strlen(reply)), 0);

    closeSocket(clientSocket);
    closeSocket(listenSocket);
    cleanupNetwork();
}
}  // namespace

int main() {

    std::thread server(runServer); // 服务端在后台线程跑
    std::this_thread::sleep_for(std::chrono::milliseconds(200)); // 等服务端就绪

    if (!initNetwork()) {
        std::println("客户端启动失败：网络初始化出错");
        return 1;
    }

    SocketHandle sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(kPort);
    inet_pton(AF_INET, kHost, &addr.sin_addr);

    if (connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::println("客户端连接失败：{}:{} 不可达", kHost, kPort);
        closeSocket(sock);
        cleanupNetwork();
        server.join();
        return 1;
    }

    send(sock, kUsername, static_cast<int>(std::strlen(kUsername)), 0);
    std::println("客户端已发送账号名：{}", kUsername);

    char reply[256];
    int received = static_cast<int>(recv(sock, reply, sizeof(reply) - 1, 0));
    if (received > 0) {
        reply[received] = '\0';
        std::println("客户端收到服务端回复：{}", reply);
    }

    closeSocket(sock);
    cleanupNetwork();
    server.join();

    return 0;
}
