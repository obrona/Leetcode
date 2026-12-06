#include <bits/stdc++.h>
using namespace std;

// it is just 2 pointer take or no take dp.
// instead of storing the sum of left half and right half just store the difference.

class Solution {
public:
    static constexpr int INVALID = -999999;
    inline static vector<int> store = vector(50000000, INVALID);
    
    vector<int> nums;
    int MIN = 0;
    int MAX = 0;
    int W;

    int to_idx(int i, int j, int diff) {
        diff += W;
        return diff
            + j * (2 * W + 1) 
            + i * nums.size() * (2 * W + 1);
    }

    int dp(int i, int j, int diff) {
        int key = to_idx(i, j, diff);
        int& ans = store[key];
        if (ans > INVALID) return ans;
        
        int opt1 = (diff == 0) ? (i <= j) : INVALID;
        if (i >= j) {
            return ans = opt1;
        }
        int opt2 = dp(i + 1, j, diff);
        int opt3 = dp(i, j - 1, diff);
        int opt4 = 2 + dp(i + 1, j - 1, diff + nums[i] - nums[j]);
        return ans = max({opt1, opt2, opt3, opt4});
        
    }

    int longestMirrorSubsequence(vector<int>& nums) {
        this->nums = nums;
        int n = nums.size();
        for (int x : nums) {
            if (x < 0) MIN += x;
            if (x > 0) MAX += x;
        }
        W = MAX - MIN;

        fill(store.begin(), store.begin() + n * n * (2 * W + 1), INVALID);

        return max(1, dp(0, nums.size() - 1, 0));
    }
};


int main() {
    Solution sol;
    vector<int> nums = {4, -5, 9, 2, 3, -4};
    int ans = sol.longestMirrorSubsequence(nums);
    println("{}", ans);
}