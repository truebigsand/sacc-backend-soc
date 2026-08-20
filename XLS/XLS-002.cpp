#include <iostream>
#include <print>
#include <string>

int main() {
    std::string name;
    int notes;
    std::string tag;
    std::cin >> name >> notes >> tag;

    std::println("{} has {} notes and follows {}.", name, notes, tag);
    return 0;
}
