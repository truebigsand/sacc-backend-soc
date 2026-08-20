#include <print>
#include <string>
#include <vector>

int main() {

    std::vector<std::string> accountNames{
        "cqx001", "lynn002", "", "tina004", "risk_user", "jack006"
    };

    int successCount = 0;
    for (const std::string& name : accountNames) {
        if (name.empty()) {
            std::println("检测到空账号名，跳过");
            continue;
        }
        if (name == "risk_user") {
            std::println("检测到风险账号 {}，停止处理", name);
            break;
        }
        std::println("正在创建账号：{}", name);
        ++successCount;
    }

    std::println("成功创建账号数量：{}", successCount);

    return 0;
}
