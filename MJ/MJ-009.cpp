#include <print>
#include <string>
#include <vector>

struct Account {
    std::string username;
    std::string nickname;
    std::string status;
};

int main() {

    Account accountA{"cqx0001", "科比", "pending"};
    Account accountB{"lynn002", "琳", "pending"};
    Account accountC{"tina004", "缇娜", "pending"};

    std::vector<Account> accounts{accountA, accountB, accountC};

    accounts[1].status = "active";

    for (const Account& account : accounts) {
        std::println("{} -> {}", account.username, account.status);
    }

    return 0;
}
