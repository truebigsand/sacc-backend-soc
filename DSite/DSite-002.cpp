#include <print>
#include <vector>

int main() {
    std::vector<int> dailyViews{120, 300, 450, 200, 150, 500, 280};

    int total = 0;
    for (int views : dailyViews) {
        total += views;
    }

    std::println("累计播放量： {}", total);
    return 0;
}
