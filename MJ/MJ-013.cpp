#include <fstream>
#include <print>
#include <string>

bool saveRecord(const std::string& username, const std::string& nickname, const std::string& passwordHash) {
    std::ofstream file{"slowfoot_accounts.txt", std::ios::app};
    if (!file.is_open()) {
        std::println("写入失败：无法打开 slowfoot_accounts.txt（检查目录权限）");
        return false;
    }

    file << username << "|" << nickname << "|" << passwordHash
         << "|创建成功\n";
    if (!file) {
        std::println("写入失败：文件写入过程中出错");
        return false;
    }
    std::println("记录已写入 slowfoot_accounts.txt");
    return true;
}

bool readRecords() {
    std::ifstream file{"slowfoot_accounts.txt"};
    if (!file.is_open()) {
        std::println("读取失败：文件 slowfoot_accounts.txt 不存在或无法打开");
        return false;
    }

    std::println("文件内容：");
    std::string line;
    while (std::getline(file, line)) {
        std::println("  {}", line);
    }
    return true;
}

int main() {

    if (!saveRecord("cqx0001", "科比", "88tceres#fls")) return 1;
    if (!saveRecord("lynn002", "琳", "998tceres#fls")) return 1;

    if (!readRecords()) return 1;

    return 0;
}
