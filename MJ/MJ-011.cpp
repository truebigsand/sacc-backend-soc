#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct AccountData {
    std::string username;
    std::string nickname;
    std::string passwordHash;
    std::string status;
};

namespace PasswordEncryptor {
std::string digest(const std::string& password) {
    std::string hash = "slf#" + password;
    std::reverse(hash.begin(), hash.end());
    return hash;
}
} // namespace PasswordEncryptor

class AccountRepository {
public:
    bool save(const AccountData& account) {
        store_.push_back(account);
        std::println("账号 {} 已保存，当前共 {} 个", account.username, store_.size());
        return true;
    }

private:
    std::vector<AccountData> store_;
};

void notifyHelloWorld() {
    std::println("Hello World!");
}

int main() {

    AccountData account{
        .username = "cqx0001",
        .nickname = "科比",
        .passwordHash = PasswordEncryptor::digest("secret888"),
        .status = "active"
    };

    AccountRepository repository;
    repository.save(account);

    notifyHelloWorld();

    return 0;
}
