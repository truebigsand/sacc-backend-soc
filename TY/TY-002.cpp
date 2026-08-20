#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <print>
#include <string>
#include <utility>
#include <vector>

std::string trim(std::string text) {
    size_t start = text.find_first_not_of(" \t");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t");
    return text.substr(start, end - start + 1);
}

std::vector<std::string> split(const std::string& text, char sep) {
    std::vector<std::string> parts;
    std::string current;
    for (char ch : text) {
        if (ch == sep) {
            if (!current.empty()) {
                parts.push_back(current);
            }
            current.clear();
        } else {
            current += ch;
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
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

class Content {
public:
    Content(int id, std::string title, std::string author, std::string platformName,
            long long views, int likes, int comments, int shares, int favorites,
            std::string tags)
        : id_(id), title_(std::move(title)), author_(std::move(author)),
          platformName_(std::move(platformName)), likes_(likes), comments_(comments),
          shares_(shares), favorites_(favorites), tags_(std::move(tags)) {
        setViews(views);  // 播放量合法性检查
    }

    int id() const { return id_; }
    const std::string& title() const { return title_; }
    const std::string& author() const { return author_; }
    const std::string& platformName() const { return platformName_; }
    long long views() const { return views_; }
    int likes() const { return likes_; }
    int comments() const { return comments_; }
    int shares() const { return shares_; }
    int favorites() const { return favorites_; }
    const std::string& tags() const { return tags_; }

    void setViews(long long views) {
        if (views < 0) {
            std::println("[ERROR] 播放量不能为负数，已拒绝修改");
            return;
        }
        views_ = views;
    }

    void show() const {
        std::println("编号：{}", id_);
        std::println("标题：{}", title_);
        std::println("作者：{}", author_);
        std::println("平台：{}", platformName_);
        std::println("播放量：{}", views_);
        std::println("点赞：{}", likes_);
        std::println("评论：{}", comments_);
        std::println("转发：{}", shares_);
        std::println("收藏：{}", favorites_);
        std::println("标签：{}", tags_);
    }

private:
    int id_;
    std::string title_;
    std::string author_;
    std::string platformName_;
    long long views_ = 0;
    int likes_;
    int comments_;
    int shares_;
    int favorites_;
    std::string tags_;
};

class Creator {
public:
    explicit Creator(std::string name, int followerCount = 0)
        : name_(std::move(name)), followerCount_(followerCount) {}

    const std::string& name() const { return name_; }
    int contentCount() const { return contentCount_; }
    double totalTrafficScore() const { return totalTrafficScore_; }

    void recordContent(double trafficScore) {
        ++contentCount_;
        totalTrafficScore_ += trafficScore;
    }

    std::string level() const {
        if (totalTrafficScore_ >= 500000) return "平台顶流";
        if (totalTrafficScore_ >= 100000) return "热门创作者";
        if (totalTrafficScore_ >= 10000) return "潜力创作者";
        return "新人创作者";
    }

private:
    std::string name_;
    int followerCount_;
    int contentCount_ = 0;
    double totalTrafficScore_ = 0.0;
};

Creator* findCreator(std::vector<Creator>& creators, const std::string& name) {
    for (Creator& creator : creators) {
        if (creator.name() == name) {
            return &creator;
        }
    }
    return nullptr;
}

class Platform {
public:
    explicit Platform(std::string name) : name_(std::move(name)) {}
    virtual ~Platform() = default;
    virtual double calculateTrafficScore(const Content& content) const = 0;
    const std::string& name() const { return name_; }

protected:
    std::string name_;
};

class DStationPlatform : public Platform {
public:
    DStationPlatform() : Platform("d站") {}
    double calculateTrafficScore(const Content& c) const override {
        return c.views() * 0.3 + c.likes() * 2 + c.comments() * 4 + c.favorites() * 6;
    }
};

class TiaoYinPlatform : public Platform {
public:
    TiaoYinPlatform() : Platform("跳音") {}
    double calculateTrafficScore(const Content& c) const override {
        return c.views() * 0.5 + c.likes() * 3 + c.comments() * 2 + c.shares() * 5;
    }
};

class BlueBookPlatform : public Platform {
public:
    BlueBookPlatform() : Platform("小蓝书") {}
    double calculateTrafficScore(const Content& c) const override {
        return c.views() * 0.3 + c.likes() * 2 + c.comments() * 3 + c.favorites() * 8;
    }
};

class SlowFootPlatform : public Platform {
public:
    SlowFootPlatform() : Platform("慢脚") {}
    double calculateTrafficScore(const Content& c) const override {
        return c.views() * 0.4 + c.likes() * 2 + c.comments() * 5 + c.shares() * 3;
    }
};

class TrafficAnalyzer {
public:
    void addPlatform(std::unique_ptr<Platform> platform) {
        platforms_[platform->name()] = std::move(platform);
    }

    bool hasPlatform(const std::string& name) const {
        return platforms_.contains(name);
    }

    double scoreFor(const Content& content) const {
        auto it = platforms_.find(content.platformName());
        if (it == platforms_.end()) {
            std::println("[ERROR] 未知平台：{}，无法计算流量分数", content.platformName());
            return 0.0;
        }
        return it->second->calculateTrafficScore(content);
    }

    std::vector<std::pair<std::string, double>> ranking(
        const std::vector<Content>& contents) const {
        std::vector<std::pair<std::string, double>> result;
        for (const Content& c : contents) {
            result.emplace_back(c.title(), scoreFor(c));
        }
        std::sort(result.begin(), result.end(),
                  [](const auto& a, const auto& b) { return a.second > b.second; });
        return result;
    }

    void analyze(const std::vector<Content>& contents,
                 const std::vector<Creator>& creators) const {
        std::println("========== 流量分析报告 ==========");

        std::println("【各内容流量分数】");
        for (const Content& c : contents) {
            std::println("  {}：{:.0f} 分", c.title(), scoreFor(c));
        }

        std::println("【排行榜】");
        auto rank = ranking(contents);
        for (size_t i = 0; i < rank.size(); ++i) {
            std::println("  TOP {}：{}，分数：{:.0f}", i + 1, rank[i].first, rank[i].second);
        }

        std::println("【平台对比】");
        std::map<std::string, std::vector<double>> byPlatform;
        for (const Content& c : contents) {
            byPlatform[c.platformName()].push_back(scoreFor(c));
        }
        for (const auto& [platform, scores] : byPlatform) {
            double sum = 0;
            for (double s : scores) {
                sum += s;
            }
            double best = *std::max_element(scores.begin(), scores.end());
            std::println("  {}：内容 {} 条，平均分 {:.0f}，最高分 {:.0f}",
                         platform, scores.size(), sum / scores.size(), best);
        }

        std::println("【标签分析】");
        std::map<std::string, int> tagCount;
        for (const Content& c : contents) {
            for (const std::string& tag : split(c.tags(), ',')) {
                ++tagCount[tag];
            }
        }
        for (const auto& [tag, count] : tagCount) {
            std::println("  {}：{} 条", tag, count);
        }

        std::println("【创作者统计】");
        for (const Creator& creator : creators) {
            std::println("  {}：内容 {} 条，总流量 {:.0f}，等级：{}",
                         creator.name(), creator.contentCount(),
                         creator.totalTrafficScore(), creator.level());
        }
    }

private:
    std::map<std::string, std::unique_ptr<Platform>> platforms_;
};

// ===== 默认测试数据 =====
void loadDefaultData(std::vector<Content>& contents, TrafficAnalyzer& analyzer) {
    contents.emplace_back(1, "三分钟看懂后端", "小明", "d站", 12000, 800, 120, 60, 300, "后端,学习,新人");
    contents.emplace_back(2, "跳音热舞挑战", "小红", "跳音", 50000, 3000, 200, 800, 100, "娱乐,舞蹈");
    contents.emplace_back(3, "小蓝书笔记：新手化妆", "小美", "小蓝书", 8000, 500, 80, 20, 600, "美妆,新人");
    contents.emplace_back(4, "慢脚生活vlog", "阿强", "慢脚", 30000, 1500, 400, 150, 200, "生活,vlog");

    analyzer.addPlatform(std::make_unique<DStationPlatform>());
    analyzer.addPlatform(std::make_unique<TiaoYinPlatform>());
    analyzer.addPlatform(std::make_unique<BlueBookPlatform>());
    analyzer.addPlatform(std::make_unique<SlowFootPlatform>());
}

void addContent(std::vector<Content>& contents, std::vector<Creator>& creators,
                const TrafficAnalyzer& analyzer) {
    std::string platform = readLine("平台（d站/跳音/小蓝书/慢脚）：");
    if (!analyzer.hasPlatform(platform)) {
        std::println("[ERROR] 未知平台：{}，不在支持列表（d站/跳音/小蓝书/慢脚），已取消添加", platform);
        return;
    }

    int nextId = 0;
    for (const Content& c : contents) {
        nextId = std::max(nextId, c.id());
    }

    Content c{nextId + 1,
              readLine("标题："),
              readLine("作者："),
              platform,
              readNumber("播放量/阅读量："),
              static_cast<int>(readNumber("点赞数：")),
              static_cast<int>(readNumber("评论数：")),
              static_cast<int>(readNumber("转发数：")),
              static_cast<int>(readNumber("收藏数：")),
              readLine("标签（逗号分隔）：")};
    contents.push_back(c);

    double score = analyzer.scoreFor(c);
    std::println("[INFO] 添加内容：{}，流量分数：{:.0f}", c.title(), score);
    if (Creator* creator = findCreator(creators, c.author())) {
        creator->recordContent(score);
        std::println("[INFO] 已计入创作者：{}", creator->name());
    }
}

void demoValidation(TrafficAnalyzer& analyzer) {
    std::println("【数据校验演示】");
    Content bad{99, "坏数据", "某人", "d站", -999, 0, 0, 0, 0, "测试"};
    std::println("  - 构造播放量 -999：{}", bad.views() == 0 ? "已被拦截，播放量为 0" : "未拦截");
    bad.setViews(-1);
    std::println("  - setViews(-1)：修改被拒绝，当前播放量 {}", bad.views());
    Content alien{100, "外星内容", "外星人", "外星平台", 100, 0, 0, 0, 0, "测试"};
    std::println("  - 未知平台内容 {}：", alien.platformName());
    analyzer.scoreFor(alien);
}

int main() {
    std::println("欢迎来到跳音算法小黑屋");
    std::println("当前身份：后端组 SOC 实习生");
    std::println("负责人：yantz");

    std::vector<Content> contents;
    std::vector<Creator> creators{
        Creator{"小明"}, Creator{"小红"}, Creator{"小美"}, Creator{"阿强"}};
    TrafficAnalyzer analyzer;
    loadDefaultData(contents, analyzer);

    // 预演：把默认数据算分并记到对应创作者头上
    for (const Content& c : contents) {
        if (Creator* creator = findCreator(creators, c.author())) {
            creator->recordContent(analyzer.scoreFor(c));
        }
    }
    std::println("[INFO] 已加载 {} 条默认测试数据，{} 个平台规则",
                 contents.size(), 4);

    while (true) {
        std::println();
        std::println("请选择你要进行的操作：");
        std::println("1. 展示所有内容数据");
        std::println("2. 生成流量分析报告");
        std::println("3. 添加一条内容数据");
        std::println("4. 数据校验演示");
        std::println("0. 退出系统");
        std::string choice = readLine("请选择：");
        if (choice == "0") {
            std::println("已退出系统，欢迎下次再来。");
            break;
        } else if (choice == "1") {
            if (contents.empty()) {
                std::println("当前还没有内容数据。");
            }
            for (const Content& c : contents) {
                c.show();
                std::println("流量分数：{:.0f}", analyzer.scoreFor(c));
                std::println();
            }
        } else if (choice == "2") {
            analyzer.analyze(contents, creators);
        } else if (choice == "3") {
            addContent(contents, creators, analyzer);
        } else if (choice == "4") {
            demoValidation(analyzer);
        } else {
            std::println("[提示] 无效选项，请输入 0-4。");
        }
    }
    return 0;
}
