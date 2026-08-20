#include <algorithm>
#include <print>
#include <string>

struct Account {
    std::string username;
    std::string nickname;
    std::string password;
    int loginDays;
};

bool prepareAccount(Account& account) {
    account.username = "cqx0001";
    account.nickname = "科比";
    account.password = "secret888";
    account.loginDays = 3;
    std::println("已准备账号信息：{}（{}）", account.username, account.nickname);
    return true;
}

bool validateAccount(const Account& account) {
    if (account.username.empty()) {
        std::println("校验失败：账号名不能为空");
        return false;
    }
    if (account.password.length() < 6) {
        std::println("校验失败：密码长度不足");
        return false;
    }
    if (account.loginDays < 0) {
        std::println("校验失败：登录天数非法");
        return false;
    }
    std::println("账号信息校验通过");
    return true;
}

std::string encryptPassword(const std::string& password) {
    std::string digest = "slf#" + password;
    std::reverse(digest.begin(), digest.end());
    std::println("密码加密完成");
    return digest;
}

bool saveAccount(const Account& account, const std::string& passwordHash) {
    std::println("账号 {} 已保存（密码摘要：{}）", account.username, passwordHash);
    return true;
}

void sendWelcomeMessage() {
    std::println("Hello World! 慢脚账号创建完成");
}

int main() {

    Account account{};

    if (!prepareAccount(account)) return 1;
    if (!validateAccount(account)) return 1;
    std::string passwordHash = encryptPassword(account.password);
    if (!saveAccount(account, passwordHash)) return 1;
    sendWelcomeMessage();

    return 0;
}
