#include <iostream>
#include <print>
#include <vector>

int calculateScore(int likes, int saves, int comments) {
    return likes * 2 + saves * 3 + comments;
}

int main() {
    int n;
    std::cin >> n;

    std::vector<int> scores;
    scores.reserve(n);
    for (int i = 0; i < n; ++i) {
        int likes, saves, comments;
        std::cin >> likes >> saves >> comments;
        scores.push_back(calculateScore(likes, saves, comments));
    }

    // 冒泡排序
    for (int i = 0; i < static_cast<int>(scores.size()) - 1; ++i) {
        for (int j = 0; j < static_cast<int>(scores.size()) - 1 - i; ++j) {
            if (scores[j] < scores[j + 1]) {
                std::swap(scores[j], scores[j + 1]);
            }
        }
    }

    for (int score : scores) {
        std::println("{}", score);
    }
    return 0;
}
