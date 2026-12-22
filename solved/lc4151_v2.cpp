#include <bits/stdc++.h>
using namespace std;

/*
1. Count multiples of the minimum.
   For a subarray with minimum m, floor(mx / m) counts how many of
   m, 2m, 3m, ... are at most mx. For example, if m = 2 and mx = 5,
   the multiples 2 and 4 each contribute one.

   Every subarray reaches m, so start with n * (n + 1) / 2. For each
   position p, put p in queries[t] for every remaining multiple
   t = 2 * nums[p], 3 * nums[p], ... up to M = max(nums).
   Each query asks how many subarrays have their minimum at p and mx >= t.

2. Count subarrays with minimum at p.
   Since the values are distinct, each subarray has a unique minimum.
   Monotonic stacks find the nearest smaller element on each side of p.
   Call their indices L and R, using -1 and n if missing. A subarray
   with minimum at p can start anywhere in [L + 1, p] and end anywhere
   in [p, R - 1]. These choices are independent, so
       total = (p - L) * (R - p).

3. Subtract the subarrays with mx < t.
   Process queries in increasing order of t. Before answering queries[t],
   activate the position of t - 1 if present and join it to each active
   neighbor. The disjoint set union (DSU) now groups active positions
   into maximal contiguous runs of values strictly below t.

   Since nums[p] < t for every query, p is active. A subarray containing
   p has mx < t exactly when it lies inside p's run. Intersect that run
   with [L + 1, R - 1] to keep p as the minimum. If the resulting
   inclusive range is [l, r], the number of such subarrays is
       below = (p - l + 1) * (r - p + 1).
   Add total - below to count those that reach this multiple.

   Distinct values give at most M/1 + M/2 + ... + M/M = O(M log M)
   queries. With union by size and path compression, the time is
   O((n + M log M) * alpha(n)) and the space is O(n + M log M).
*/

struct DSU {
    vector<int> left, right, parent;

    DSU(int len): left(len), right(len), parent(len) {
        for (int i = 0; i < len; i++) {
            left[i] = right[i] = parent[i] = i;
        }
    }

    int find(int v) {
        int &p = parent[v];
        return p == v ? v : p = find(p);
    }

    array<int, 2> get_range(int v) {
        int p = find(v);
        return {left[p], right[p]};
    }

    void join(int u, int v) {
        int pu = find(u), pv = find(v);
        if (right[pu] - left[pu] + 1 < right[pv] - left[pv] + 1) {
            swap(pu, pv);
        }

        parent[pv] = pu;
        left[pu] = min(left[pu], left[pv]);
        right[pu] = max(right[pu], right[pv]);
    }
};

vector<int> first_left_less(const vector<int>& nums) {
    int n = nums.size();
    vector<int> out(nums.size(), -1);
    vector<pair<int,int>> stack; // {idx, val}
    stack.reserve(n);
    for (int i = n - 1; i >= 0; i--) {
        while (!stack.empty() && stack.back().second > nums[i]) {
            out[stack.back().first] = i;
            stack.pop_back();
        }
        stack.emplace_back(i, nums[i]);
    }
    return out;
}

vector<int> first_right_less(const vector<int>& nums) {
    int n = nums.size();
    vector<int> out(n, n);
    vector<pair<int,int>> stack; // {idx, val}
    stack.reserve(n);
    for (int i = 0; i < n; i++) {
        while (!stack.empty() && stack.back().second > nums[i]) {
            out[stack.back().first] = i;
            stack.pop_back();
        }
        stack.emplace_back(i, nums[i]);
    }
    return out;
}

class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        int n = nums.size();
        int M = *max_element(nums.begin(), nums.end());
        vector<int> position(M + 1, -1);
        DSU dsu(nums.size());
        auto left_lims = first_left_less(nums);
        auto right_lims = first_right_less(nums);

        long long ans = 1LL * n * (n + 1) / 2; // each subarray contributes at least 1 because mx >= mn

        // Each multiple of the minimum contributes one more if mx >= t.
        vector<vector<int>> queries(M + 1);
        for (int i = 0; i < n; i++) {
            position[nums[i]] = i;
            for (int t = 2 * nums[i]; t <= M; t += nums[i]) {
                queries[t].push_back(i);
            }
        }

        for (int t = 2; t <= M; t++) {
            int idx = position[t - 1];
            if (idx != -1) {
                if (idx > 0 && nums[idx - 1] < t) dsu.join(idx, idx - 1);
                if (idx < n - 1 && nums[idx + 1] < t) dsu.join(idx, idx + 1);
            }

            for (int p : queries[t]) {
                int left_lim = left_lims[p];
                int right_lim = right_lims[p];

                // Subtract subarrays with minimum at p and maximum below t.
                // DSU endpoints are inclusive, while the smaller elements are excluded.
                auto [l, r] = dsu.get_range(p);
                l = max(left_lim + 1, l);
                r = min(right_lim - 1, r);
                long long total = 1LL * (p - left_lim) * (right_lim - p);
                long long below = 1LL * (p - l + 1) * (r - p + 1);
                ans += total - below;
            }
        }

        return ans;
    }
};
