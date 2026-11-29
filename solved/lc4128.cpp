#include <bits/stdc++.h>
using namespace std;

// for each range [l, r] store sum(arr[l] + arr[l + 1] + ... + arr[r])
// and sum(arr[l] + 2 * arr[l + 1] + ... + (r - l + 1) * arr[r])
// merge accordingly, take in a new arguement offset to determine the start coefficient 
// as it need not start from 1 can start from 2, 3, 4 etc.

struct Store {
    long long sum = 0; // x1 + x2 + x3 ... xN
    long long stair_sum = 0; // x1 + 2 * x2 + 3 * x3 ... N * xN
};

Store merge(const Store& s1, const Store& s2, int offset) {
    Store s;
    s.sum = s1.sum + s2.sum;
    s.stair_sum = s1.stair_sum + (offset - 1) * s2.sum + s2.stair_sum;
    return s;
}

struct SegTree {
    int len;
    vector<Store> tree;

    int left(int p) { return (p << 1) + 1; }

    int right(int p) { return (p << 1) + 2; }

    int mid(int s, int e) { return (s + e) >> 1; }

    SegTree(const vector<int>& nums): len(nums.size()), tree(4 * len, Store()) {
        build(nums);
    }

    const Store& build(const vector<int>& nums, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;
        if (s == e) return tree[p] = {nums[s], nums[s]};
        
        int m = mid(s, e);
        const auto& s1 = build(nums, left(p), s, m);
        const auto& s2 = build(nums, right(p), m + 1, e);
        int offset = m - s + 1 + 1;
        return tree[p] = merge(s1, s2, offset);
    }

    Store range_query(int l, int r, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;
        if (s == l && e == r) return tree[p];

        int m = mid(s, e);
        if (r <= m) return range_query(l, r, left(p), s, m);
        if (l > m) return range_query(l, r, right(p), m + 1, e);

        Store lres = range_query(l, m, left(p), s, m);
        Store rres = range_query(m + 1, r, right(p), m + 1, e);
        return merge(lres, rres, m - l + 1 + 1);
    }

    void point_update(int i, int v, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;
        if (s == e) {
            tree[p] = {v, v};
            return;
        }

        int m = mid(s, e);
        if (i <= m) point_update(i, v, left(p), s, m);
        else if (i > m) point_update(i, v, right(p), m + 1, e);
        tree[p] = merge(tree[left(p)], tree[right(p)], m - s + 1 + 1);
    }
};

class Solution {
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
        SegTree st(nums);
        vector<long long> out;

        for (auto& q : queries) {
            if (q[0] == 1) st.point_update(q[1], q[2]);
            else out.push_back(st.range_query(q[1], q[2]).stair_sum);
        }

        return out;
    }
};

int main() {
    Solution sol;

    vector<int> nums = {1, 2, 3, 4, 5};
    vector<vector<int>> queries = {{2, 0, 2}, {1, 2, 6}, {2, 1, 3}, {2, 3, 4}};

    auto ans = sol.rangeWeightedSum(nums, queries);
    for (auto x : ans) cout << x << " ";
    cout << endl;
}
