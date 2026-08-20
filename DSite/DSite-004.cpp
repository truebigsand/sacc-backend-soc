#include <print>
#include <string>
#include <utility>

class Video {
public:
    Video(std::string title, std::string author, int views, int likes)
        : title_(std::move(title)), author_(std::move(author)),
          views_(views), likes_(likes) {}

    void show() const {
        std::println("视频标题：{}", title_);
        std::println("UP主：{}", author_);
        std::println("播放量：{}", views_);
        std::println("点赞数：{}", likes_);
    }

    void like() { ++likes_; }

    int likes() const { return likes_; }

private:
    std::string title_;
    std::string author_;
    int views_;
    int likes_;
};

int main() {
    Video video{"Python后端开发入门", "D站技术UP主", 10000, 500};

    video.show();
    video.like();
    std::println("点赞成功！");
    std::println("当前点赞数： {}", video.likes());

    return 0;
}
