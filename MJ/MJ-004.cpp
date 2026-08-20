#include <print>
#include <iostream>
#include <string>

std::string Ask(std::string_view question) {
    std::print("{}", question);
    std::string result;
    getline(std::cin, result); // 根据 ADL，此处 getline 可省略 std::
    return result;
}

int main() {

    std::string username = Ask("请输入用户名：");
    if (username.empty()) {
        std::println("用户名不能为空");
        return 0;
    }

    std::string password = Ask("请输入密码：");
    if (password.length() < 6) {
        std::println("密码长度不足");
        return 0;
    }

    std::string status = Ask("请输入账号状态：");
    if (status == "blocked") {
        std::println("账号风险拦截");
        return 0;
    }

    std::string days_string = Ask("请输入登录天数：");
    int days = -1;
    try {
        days = std::stoi(days_string);
    } catch (std::invalid_argument) {
        std::println("登录天数格式错误");
        return 0;
    } catch (std::out_of_range) {
        std::println("登录天数范围超限");
        return 0;
    }
    if (days < 0) {
        std::println("登录天数范围超限");
        return 0;
    }

    std::println("账号校验通过");

    return 0;
}