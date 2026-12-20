#include <bits/stdc++.h>
using namespace std;

struct Sieve {
    int n;
    vector<bool> store;

    Sieve(int n): n(n), store(n + 1, true) {
        store[0] = store[1] = false;
        for (int p = 2; p * p <= n; p++) {
            if (store[p]) {
                for (int multiple = p * p; multiple <= n; multiple += p) {
                    store[multiple] = false;
                }
            }
        }
    }

    bool is_prime(int n) {
        if (n > this->n) throw invalid_argument("out of computed results");
        return store[n];
    }
};

Sieve sieve{int(1e7)};

class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        vector<int> store(nums.size(), 1);

        int res = 1;
        for (int i = 0; i < nums.size(); i++) {
            int &best = store[i];
            for (int j = 0; j < i; j++) {
                if (sieve.is_prime(abs(nums[i] - nums[j]))) {
                    best = max(best, 1 + store[j]);
                }
                res = max(best, res);
            }
        }

        return res;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1, 4, 10, 9, 6};

    int ans = sol.longestGoodSubsequence(nums);
    println("{}", ans);
}