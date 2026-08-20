#include <atomic>
#include <chrono>
#include <print>
#include <string>
#include <thread>
#include <vector>

void createAccount(std::string_view username, std::atomic<int>& successCount) {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    std::println("账号 {} 创建完成", username);
    successCount.fetch_add(1);
}

int main() {

    std::vector<std::string> tasks{
        "cqx001", "lynn002", "tina004", "jack006", "may007", "kobe008"
    };

    std::atomic<int> successCount{0};
    std::vector<std::thread> workers;
    workers.reserve(tasks.size());

    for (const std::string& name : tasks) {
        workers.emplace_back(createAccount, name, std::ref(successCount));
    }

    for (std::thread& worker : workers) {
        worker.join();
    }

    std::println("成功创建账号数量：{}", successCount.load());

    return 0;
}
