#include <bits/stdc++.h>
using namespace std;

// only have at most 26C2 + 26 = 351 different queries.
// for each character store the index of the 1st occurence and the last occurences.
// then iterate from split index i = 0 to n - 1 and find the smallest split index.
// with only 351 different queries brute force will work too lol.

class Solution {
public:
    
    
    int compute(const string& s, const string& q) {
        vector<bool> seen(26, false);
        vector<int> left_distint(s.size(), 0);
        for (int i = 0; i < s.size(); i++) {
            char c = s[i];
            if (c < q[0] or c > q[1]) {
                left_distint[i] = (i > 0) ? left_distint[i - 1] : 0;
                continue;
            }

            bool has_seen = seen[c - 'a'];
            if (!has_seen) {
                left_distint[i] = (i > 0) ? left_distint[i - 1] + 1 : 1;
            } else {
                left_distint[i] = (i > 0) ? left_distint[i - 1] : 0;
            }
            seen[c - 'a'] = true;
        }

        fill(seen.begin(), seen.end(), false);
        vector<int> right_distinct(s.size(), 0);
        for (int i = s.size() - 1; i >= 0; i--) {
            char c = s[i];
            if (c < q[0] or c > q[1]) {
                right_distinct[i] = (i < s.size() - 1) ? right_distinct[i + 1] : 0;
                continue;
            }

            bool has_seen = seen[c - 'a'];
            if (!has_seen) {
                right_distinct[i] = (i < s.size() - 1) ? right_distinct[i + 1] + 1 : 1;
            } else {
                right_distinct[i] = (i < s.size() - 1) ? right_distinct[i + 1] : 0;
            }
            seen[c - 'a'] = true;
        }

        for (int i = 0; i < s.size() - 1; i++) {
            if (left_distint[i] == right_distinct[i + 1]) return i;
        }
        return -1;
    }

    vector<int> balancedSplits(string s, vector<string>& queries) {
        unordered_map<string, int> store;
        vector<int> res;
        for (const string& q : queries) {
            if (store.contains(q)) {
                res.push_back(store[q]);
                continue;
            }
            int ans = store[q] = compute(s, q);
            res.push_back(ans);
        }
        return res;
    }
};

int main() {
    Solution sol;

    string s = "abcba";
    vector<string> queries = {"ac", "aa", "bb", "yz"};

    auto ans = sol.balancedSplits(s, queries);
    for (int x : ans) {
        print("{} ", x);
    }
    println();
}