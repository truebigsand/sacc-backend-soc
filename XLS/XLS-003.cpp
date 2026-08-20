#include <iostream>
#include <print>

int main() {
    int n;
    std::cin >> n;

    int longCount = 0;
    for (int i = 0; i < n; ++i) {
        int length;
        std::cin >> length;
        if (length > 20) {
            ++longCount;
        }
    }

    std::println("{}", longCount);
    return 0;
}
