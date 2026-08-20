#include <algorithm>
#include <print>
#include <string>

struct Account {
    std::string username;
    std::string nickname;
    std::string passwordHash;
    std::string status;
    int createSeq;
};

std::string makePasswordHash(const std::string& password) {
    std::string hash = "slf#" + password;
    std::reverse(hash.begin(), hash.end());
    return hash;
}

void printAccount(const Account& account) {
    std::println("账号信息卡（创建序号 {}）：", account.createSeq);
    std::println("  账号名：{}", account.username);
    std::println("  昵称：{}", account.nickname);
    std::println("  密码摘要：{}", account.passwordHash);
    std::println("  状态：{}", account.status);
}

int main() {

    Account account{
        .username = "cqx0001",
        .nickname = "科比",
        .passwordHash = makePasswordHash("secret888"),
        .status = "active",
        .createSeq = 1
    };

    printAccount(account);

    return 0;
}
