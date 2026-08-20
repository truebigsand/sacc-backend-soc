#include <iostream>
#include <print>
#include <string>
#include <vector>

struct Content {
    int id;
    std::string title;
    std::string author;
    std::string platform;
    long long views;
    int likes;
    int comments;
    int shares;
    int favorites;
    std::string tags;
};

std::string trim(std::string text) {
    size_t start = text.find_first_not_of(" \t");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t");
    return text.substr(start, end - start + 1);
}

std::string readLine(const std::string& prompt) {
    std::print("{}", prompt);
    std::string line;
    std::getline(std::cin, line);
    return trim(line);
}

long long readNumber(const std::string& prompt) {
    std::string line = readLine(prompt);
    try {
        size_t used = 0;
        long long value = std::stoll(line, &used);
        if (used != line.size()) {
            throw std::invalid_argument("");
        }
        return value;
    } catch (...) {
        std::println("[提示] “{}” 不是合法数字，已按 0 处理", line);
        return 0;
    }
}

void showWelcome() {
    std::println("欢迎来到跳音流量观察台");
    std::println("当前身份：后端组 SOC 实习生");
    std::println("负责人：yantz");
}

void showMenu() {
    std::println();
    std::println("请选择你要进行的操作：");
    std::println("1. 添加一条内容数据");
    std::println("2. 查看所有内容数据");
    std::println("3. 计算并展示流量等级");
    std::println("4. 搜索指定标题或作者");
    std::println("0. 退出系统");
}

void showContent(const Content& c) {
    std::println("编号：{}", c.id);
    std::println("标题：{}", c.title);
    std::println("作者：{}", c.author);
    std::println("平台：{}", c.platform);
    std::println("播放量：{}", c.views);
    std::println("点赞：{}", c.likes);
    std::println("评论：{}", c.comments);
    std::println("转发：{}", c.shares);
    std::println("收藏：{}", c.favorites);
    std::println("标签：{}", c.tags);
}

void addContent(std::vector<Content>& contents) {
    Content c;
    c.id = static_cast<int>(contents.size()) + 1;
    c.title = readLine("标题：");
    c.author = readLine("作者：");
    c.platform = readLine("平台（d站/跳音/小蓝书/慢脚）：");
    c.views = readNumber("播放量/阅读量：");
    c.likes = static_cast<int>(readNumber("点赞数："));
    c.comments = static_cast<int>(readNumber("评论数："));
    c.shares = static_cast<int>(readNumber("转发数："));
    c.favorites = static_cast<int>(readNumber("收藏数："));
    c.tags = readLine("标签（逗号分隔）：");
    contents.push_back(c);
    std::println("[INFO] 添加内容：{}", c.title);
}

void listContents(const std::vector<Content>& contents) {
    if (contents.empty()) {
        std::println("当前还没有内容数据，运营同学还没开始发疯。");
        return;
    }
    for (const Content& c : contents) {
        showContent(c);
        std::println();
    }
}

double calculateTrafficScore(const Content& c) {
    return c.views * 0.4 + c.likes * 2 + c.comments * 3 + c.shares * 4 + c.favorites * 5;
}

std::string getTrafficLevel(double score) {
    if (score >= 200000) return "爆款候选";
    if (score >= 50000) return "大爆预备";
    if (score >= 10000) return "小爆一下";
    if (score >= 1000) return "有点水花";
    return "无人问津";
}

void showTrafficLevels(const std::vector<Content>& contents) {
    if (contents.empty()) {
        std::println("当前还没有内容数据，先添加再计算吧。");
        return;
    }
    for (const Content& c : contents) {
        double score = calculateTrafficScore(c);
        std::println("编号 {}：{} → 流量分数：{:.0f}，等级：{}",
                     c.id, c.title, score, getTrafficLevel(score));
    }
}

void searchContents(const std::vector<Content>& contents) {
    std::string keyword = readLine("请输入关键词：");
    if (keyword.empty()) {
        std::println("关键词不能为空，请输入内容。");
        return;
    }
    int matchCount = 0;
    for (const Content& c : contents) {
        if (c.title.find(keyword) != std::string::npos ||
            c.author.find(keyword) != std::string::npos) {
            std::println("编号 {}：{}（作者：{}）", c.id, c.title, c.author);
            ++matchCount;
        }
    }
    if (matchCount == 0) {
        std::println("没有找到匹配的内容。");
    } else {
        std::println("共找到 {} 条匹配。", matchCount);
    }
}

int main() {
    showWelcome();
    std::vector<Content> contents;

    while (true) {
        showMenu();
        std::string choice = readLine("请选择：");
        if (choice == "0") {
            std::println("已退出系统，欢迎下次再来。");
            break;
        } else if (choice == "1") {
            addContent(contents);
        } else if (choice == "2") {
            listContents(contents);
        } else if (choice == "3") {
            showTrafficLevels(contents);
        } else if (choice == "4") {
            searchContents(contents);
        } else {
            std::println("[提示] 无效选项，请输入 0-4。");
        }
    }
    return 0;
}
