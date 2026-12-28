#include <bits/stdc++.h>
using namespace std;

// good subarray means AND = GCD.
// just use the hints leetcode gave.
// group queries by their right endpoints.
// store[l] = # of subarrays starting at index l ending at index r or lesser with AND = GCD.
// when increasing r to r + 1, do some preprocessing to find what are the new subarrays 
// ending at r + 1 that have AND = GCD
// then we do a range add.
// basically the function merge finds the the left indexes, l1, l2 ...
// s,t [li, r] is a good subarray
// for queries ending at r, we do a range sum query

struct SegTree {
    int len;
    vector<long long> tree;
    vector<long long> lazy;

    SegTree(int len): len(len), tree(4 * len, 0), lazy(4 * len, 0) {}

    int left(int p)  { 
        return (p << 1) + 1; 
    }
    
    int right(int p) { 
        return (p << 1) + 2; 
    }
    
    int mid(int s, int e) {
        return s + ((e - s) >> 1);
    } 

    void push_down(int p, int s, int e) {
        if (lazy[p] == 0 || s == e) return;

        int m = mid(s, e);

        tree[left(p)] += lazy[p] * (m - s + 1);
        tree[right(p)] += lazy[p] * (e - m);

        lazy[left(p)] += lazy[p];
        lazy[right(p)] += lazy[p];

        lazy[p] = 0;
    }

    void range_add(int l, int r, long long val, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;
        
        if (s == l && e == r) {
            tree[p] += (e - s + 1) * val;
            lazy[p] += val;
            return;
        }

        push_down(p, s, e);
        int m = mid(s, e);
        if (r <= m) {
            range_add(l, r, val, left(p), s, m);
        } else if (l > m) {
            range_add(l, r, val, right(p), m + 1, e);
        } else {
            range_add(l, m, val, left(p), s, m);
            range_add(m + 1, r, val, right(p), m + 1, e);
        }
        tree[p] = tree[left(p)] + tree[right(p)];
    }

    long long range_sum(int l, int r, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;

        if (s == l && e == r) return tree[p];

        push_down(p, s, e);
        int m = mid(s, e);
        if (r <= m) {
            return range_sum(l, r, left(p), s, m);
        } else if (l > m) {
            return range_sum(l, r, right(p), m + 1, e);
        } else {
            return range_sum(l, m, left(p), s, m) + range_sum(m + 1, r, right(p), m + 1, e);
        }
    }
};

// since we do left to right, start is 0.
vector<pair<int, uint32_t>> get_next_range(
    const vector<pair<int,uint32_t>> prev_ranges,
    const vector<uint32_t>& arr,
    int i,
    function<uint32_t(uint32_t, uint32_t)> func
) {
    vector<pair<int, uint32_t>> out;
    out.reserve(128);

    int p = i;
    uint32_t curr = arr[i];

    for (auto it = prev_ranges.rbegin(); it != prev_ranges.rend(); it++) {
        auto [idx, val] = *it;
        uint32_t next = func(curr, val);
        if (next != curr) {
            out.emplace_back(p, curr);
            p = idx;
            curr = next;
        }
    }
    out.emplace_back(p, curr);
    reverse(out.begin(), out.end());

    return out;
}

void merge(
    const vector<pair<int, uint32_t>> and_range,
    const vector<pair<int, uint32_t>> gcd_range,
    SegTree& st
) {
    if (and_range.size() == 0 || gcd_range.size() == 0 || and_range.back().first != gcd_range.back().first) return;

    int curr_idx = and_range.back().first;
    uint32_t c1 = and_range.back().second;
    uint32_t c2 = gcd_range.back().second;
    int p1 = and_range.size() - 2;
    int p2 = gcd_range.size() - 2;

    while (curr_idx > -1) {
        int lim1 = (p1 >= 0) ? and_range[p1].first : -1;
        int lim2 = (p2 >= 0) ? gcd_range[p2].first : -1;
        int lim = max(lim1, lim2);

        if (c1 == c2) {
            st.range_add(lim + 1, curr_idx, 1);
        }

        curr_idx = lim;
        if (lim1 == lim) {
            if (p1 >= 0) c1 = and_range[p1].second;
            p1--;
        }
        if (lim2 == lim) {
            if (p2 >= 0) c2 = gcd_range[p2].second;
            p2--;
        }
    }
}

// each pair is [left endpoint, idx]
vector<vector<pair<int, int>>> rearrange(int n, const vector<vector<int>> queries) {
    vector<vector<pair<int,int>>> out(n);
    for (int i = 0; i < queries.size(); i++) {
        auto& q = queries[i];
        out[q[1]].emplace_back(q[0], i);
    }
    return out;
}

class Solution {
public:
    vector<long long> countSubarrays(vector<int>& nums, vector<vector<int>>& queries) {
        vector<uint32_t> arr(nums.begin(), nums.end());

        auto queries2 = rearrange(nums.size(), queries);
        vector<long long> out(queries.size(), 0);

        vector<pair<int,uint32_t>> and_ranges, gcd_ranges;
        SegTree st(nums.size());

        for (int r = 0; r < nums.size(); r++) {
            and_ranges = get_next_range(move(and_ranges), arr, r, bit_and<uint32_t>{});
            gcd_ranges = get_next_range(move(gcd_ranges), arr, r, gcd<uint32_t, uint32_t>);
            merge(and_ranges, gcd_ranges, st);

            for (auto [l, idx] : queries2[r]) {
                out[idx] = st.range_sum(l, r);
            }
        }

        return out;
    }
};

int main() {
    Solution sol;

    vector<int> nums = {2, 6, 3};
    vector<vector<int>> queries = {{0, 2}, {1, 2}, {0, 1}};

    auto ans = sol.countSubarrays(nums, queries);
    for (auto x : ans) cout << x << " ";
    cout << endl;
}