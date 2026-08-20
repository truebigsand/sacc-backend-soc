#include <print>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<int> nums{2, 7, 11, 15};
    int target = 9;

    std::unordered_map<int, int> index;
    int left = -1;
    int right = -1;
    for (int i = 0; i < nums.size(); ++i) {
        int need = target - nums[i];
        if (index.contains(need)) {
            left = index[need];
            right = i;
            break;
        }
        index[nums[i]] = i;
    }

    if (left == -1) {
        std::println("未找到匹配组合");
    } else {
        std::println("[{}, {}]", left, right);
    }

    return 0;
}
