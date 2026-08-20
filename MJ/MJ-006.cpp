#include <algorithm>
#include <format>
#include <print>
#include <string>

bool validateAccount(const std::string& username, const std::string& password) {
    if (username.empty()) {
        std::println("账号名不能为空");
        return false;
    }
    if (password.length() < 6) {
        std::println("密码长度不足");
        return false;
    }
    return true;
}

std::string encryptPassword(const std::string& password) {
    std::string digest = "slf#" + password;
    std::reverse(digest.begin(), digest.end());
    return digest;
}

std::string buildWelcomeMessage(const std::string& username) {
    return std::format("Hello World! 账号 {} 诞生了", username);
}

int main() {

    std::string username = "cqx001";
    std::string password = "secret888";

    if (!validateAccount(username, password)) {
        return 0;
    }

    std::string digest = encryptPassword(password);
    std::println("密码摘要：{}", digest);

    std::println("{}", buildWelcomeMessage(username));

    return 0;
}
