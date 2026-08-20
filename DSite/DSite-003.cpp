#include <memory>
#include <print>
#include <vector>

class User {
public:
    virtual void watch() const { std::println("观看普通视频"); }
    virtual ~User() = default;
};

class VipUser : public User {
public:
    void watch() const override { std::println("观看VIP视频"); }
};

int main() {
    std::vector<std::unique_ptr<User>> users;
    users.push_back(std::make_unique<User>());
    users.push_back(std::make_unique<VipUser>());

    for (const auto& user : users) {
        user->watch();
    }

    return 0;
}
