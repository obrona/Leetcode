#include <unordered_map>
#include <vector>
#include <print>
using namespace std;

int digit_sum(int n) {
    int res = 0;
    for (int x = n; x > 0; x /= 10) res += x % 10;
    return res;
}


class Solution {
public:
    long long countPairs(vector<int>& nums, int d) {
        unordered_map<int, int> store;
        long long res = 0;
        for (int i = 0; i < nums.size(); i++) {
            if (i - d >= 0) {
                store[digit_sum(nums[i - d])]++;
            }
            res += store[digit_sum(nums[i])];
        }

        return res;
    }
};

int main() {
    Solution sol;
    
    vector<int> nums = {13, 23, 5, 31};
    int d = 2;

    auto ans = sol.countPairs(nums, d);
    println("{}", ans);

    
}