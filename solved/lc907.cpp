#include <bits/stdc++.h>
using namespace std;

// process elements from smallest to largest.
// key here is to consider the subarray where element x at pos i
// is the minimum.
// eg it is [l, r]
// then we have (i - l + 1) * (r - i + 1) choices.
// for equal value elements, we process the ones on the left first.
// later equal value elements cannot cross the equal value elements encountered earlier
// on the left.

class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        vector<pair<int,int>> a; // idx, val
        int n = arr.size();
        for (int i = 0; i < n; i++) {
            a.emplace_back(i, arr[i]);
        }
        sort(a.begin(), a.end(), [](auto& p1, auto& p2) { 
            return (p1.second < p2.second) || (p1.second == p2.second && p1.first < p2.first);
        });

        set<int> used;
        long long cnt = 0;
        for (auto [i, v] : a) {
            auto it = used.insert(i).first;
            int l = it == used.begin() ? 0 : *prev(it) + 1;
            int r = next(it) == used.end() ? n - 1 : *next(it) - 1;

            cnt += 1LL * v * (i - l + 1) * (r - i + 1);
            cnt %= 1000000007;
        }

        return cnt;
    }
};

int main() {
    Solution sol;
    vector<int> arr = {3, 1, 2, 4};
    auto ans = sol.sumSubarrayMins(arr);
    cout << ans << endl;
}
