#include <iostream>
#include <print>

int calculateScore(int likes, int saves) {
    return likes * 2 + saves * 3;
}

int main() {
    int likes, saves;
    std::cin >> likes >> saves;

    std::println("{}", calculateScore(likes, saves));
    return 0;
}
