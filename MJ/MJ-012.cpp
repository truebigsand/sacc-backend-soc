#include <format>
#include <print>
#include <string>

std::string trim(std::string text) {
    size_t start = text.find_first_not_of(" \t");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t");
    return text.substr(start, end - start + 1);
}

std::string replaceAll(std::string text, const std::string& from,
                       const std::string& to) {
    size_t pos = 0;
    while ((pos = text.find(from, pos)) != std::string::npos) {
        text.replace(pos, from.length(), to);
        pos += to.length();
    }
    return text;
}

int main() {

    std::string username = trim("  cqx001  ");
    std::println("处理后的账号名：[{}]", username);

    if (trim("   ").empty()) {
        std::println("账号名为空");
    }

    std::string password = "cqx001abc";
    if (password.find(username) != std::string::npos) {
        std::println("风险提示：密码包含账号名，安全性堪忧");
    }

    std::string nickname = replaceAll("我要退款，立刻退款", "退款", "***");
    std::println("处理后的昵称：{}", nickname);

    std::println("{}", std::format("Hello World! 欢迎 {}", username));

    return 0;
}
