#include <iostream>
#include <print>
#include <string>
#include <utility>

class Note {
public:
    Note(std::string title, int likes)
        : title_(std::move(title)), likes_(likes) {}

    void addLike() { ++likes_; }

    std::string getInfo() const {
        return title_ + ": " + std::to_string(likes_);
    }

private:
    std::string title_;
    int likes_;
};

int main() {
    std::string title;
    int likes;
    std::cin >> title >> likes;

    Note note{title, likes};

    int n;
    std::cin >> n;
    for (int i = 0; i < n; ++i) {
        note.addLike();
    }

    std::println("{}", note.getInfo());
    return 0;
}
