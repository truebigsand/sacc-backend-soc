#include <print>
#include <vector>

struct Account {
    std::string Username;
    std::string Nickname;
    std::string Password;
    int LoginDays;
    bool IsNewUser;
};

void PrintAccount(Account account) {
    std::println("账号信息卡：");
    std::println("账号名：{}", account.Username);
    std::println("昵称：{}", account.Nickname);
    std::println("登录天数：{}", account.LoginDays);
    std::println("新用户：{}", account.IsNewUser ? "是" : "否");
}

int main() {

    std::vector<int> loginTimes{1, 2, 3, 4, 5, 6, 7}; // 保存 7 天

    loginTimes[2] = 5; // 修改第三天

    std::println("第1天登录次数：{}", loginTimes[0]);
    std::println("第7天登录次数：{}", loginTimes[6]);
    std::println("记录天数：{}", loginTimes.size());

    Account man{
        .Username = "Kobe-Bryant",
        .Nickname = "牢大",
        .Password = "12#$56&*",
        .LoginDays = 7,
        .IsNewUser = true
    };

    PrintAccount(man);

    return 0;
}