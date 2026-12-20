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

class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        Sieve sieve(nums.size());
        
        vector<int> primes;
        primes.reserve(nums.size());
        for (int p = 2; p <= nums.size(); p++) {
            if (sieve.is_prime(p)) primes.push_back(p);
        }

        vector<int> store(nums.size(), 0);
        for (int i = 0; i < nums.size(); i++) {
            int& best = store[i] = 1;
            for (int p : primes) {
                if (p > i) break;
                best = max(best, 1 + store[i - p]);
            }
        }

        return *max_element(store.begin(), store.end());
    }
};

int main() {
    Solution sol;
    vector<int> nums = {12, 5, 10, 13, 15, 6};

    int ans = sol.longestGoodSubsequence(nums);
    println("{}", ans);
}