#include <algorithm>
#include <print>
#include <string>

class Account {
public:
    Account(std::string username, std::string password, std::string status)
        : username_(std::move(username)), status_(std::move(status)) {
        setPassword(std::move(password));
    }

    const std::string& username() const { return username_; }

    const std::string& passwordHash() const { return passwordHash_; }

    void setPassword(std::string password) {
        passwordHash_ = "slf#" + password;
        std::reverse(passwordHash_.begin(), passwordHash_.end());
    }

    bool canLogin() const { return status_ == "active"; }

    const std::string& status() const { return status_; }

private:
    std::string username_;
    std::string passwordHash_;
    std::string status_;
};

int main() {

    Account account{"cqx0001", "secret888", "active"};

    std::println("账号名：{}", account.username());
    std::println("密码摘要：{}", account.passwordHash());
    std::println("当前状态：{}", account.status());
    std::println("是否可以登录：{}", account.canLogin() ? "是" : "否");

    account.setPassword("newpass99");
    std::println("更新密码后摘要：{}", account.passwordHash());

    Account blocked{"badboy", "123456", "blocked"};
    std::println("{} 是否可以登录：{}", blocked.username(), blocked.canLogin() ? "是" : "否");

    return 0;
}
