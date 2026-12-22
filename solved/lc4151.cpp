#include <bits/stdc++.h>
using namespace std;

// can only come up with a O(MlogMlogN) solution.
// M is the max value in the array.
// let x be the minimum value of a subarray
// use monotonic stack to find the 1st index to the left s.t arr[j] < x
// and also the 1st index to the right s.t arr[k] < x
// so we have (i - j) * (k - i) subarrays that contribute 1 to the extremum ratio sum.
// then we find the 1st index to the left s.t arr[j2] >= 2x
// and also find 1st index to the right s.t arr[k2] >= 2x
// then (i - j) * (k - i) - (i - j2) * (k2 - i) contribute another 1 to the extremum ratio sum.
// notice that the left 'endpoint' only move left and the right 'endpoint' only moves right.
// because all elems in the array are distinct, for x (which only appear 1 time), we do this N / x times.
// the threshold is 2x, 3x, 4x until kx > M.

struct SegTree {
    int len;
    vector<int> tree;

    SegTree(const vector<int>& arr): len(arr.size()), tree(4 * len) {
        build(arr);
    }

    int mid(int s, int e) { return s + ((e - s) >> 1); }

    int left(int p) { return (p << 1) + 1; }

    int right(int p) { return (p << 1) + 2; }

    int build(const vector<int>& arr, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;
        if (s == e) return tree[p] = arr[s];
        int m = mid(s, e);
        return tree[p] = max(build(arr, left(p), s, m), build(arr, right(p), m + 1, e));
    }


    // find the smallest index in [l, r] s.t arr[i] >= val
    // if cannot find return r + 1.
    int query_right(int l, int r, int val, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;

        if (s == l && e == r && tree[p] < val) return r + 1;
        if (s == e) return (tree[p] >= val) ? s : s + 1;

        int m = mid(s, e);
        if (r <= m) return query_right(l, r, val, left(p), s, m);
        else if (l > m) return query_right(l, r, val, right(p), m + 1, e);

        int ans = query_right(l, m, val, left(p), s, m);
        if (ans <= m) return ans;
        return query_right(m + 1, r, val, right(p), m + 1, e);
    }

    // find the greatest index in [l, r] s.t arr[i] >= val
    // if cannot find return l - 1
    int query_left(int l, int r, int val, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;

        if (s == l && e == r && tree[p] < val) return l - 1;
        if (s == e) return (tree[p] >= val) ? s : s - 1;

        int m = mid(s, e);
        if (r <= m) return query_left(l, r, val, left(p), s, m);
        else if (l > m) return query_left(l, r, val, right(p), m + 1, e);

        int ans = query_left(m + 1, r, val, right(p), m + 1, e);
        if (ans >= m + 1) return ans;
        return query_left(l, m, val, left(p), s, m);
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

long long mult(int a, int b) {
    return (long long) a * b;
}

class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        SegTree st(nums);
        auto left_limits = first_left_less(nums);
        auto right_limits = first_right_less(nums);
        int M = *max_element(nums.begin(), nums.end());
        
        long long ans = 0;

        for (int i = 0; i < nums.size(); i++) {
            int left_lim = left_limits[i];
            int right_lim = right_limits[i];

            auto total = (long long) (i - left_lim) * (right_lim - i);
            ans += total;

            int lptr = i;
            int rptr = i;
            for (int t = 2 * nums[i]; t <= M && (lptr > left_lim || rptr < right_lim); t += nums[i]) {
                // Once a side has no match, higher thresholds cannot restore one.
                if (lptr > left_lim) lptr = st.query_left(left_lim + 1, lptr, t);
                if (rptr < right_lim) rptr = st.query_right(rptr, right_lim - 1, t);

                long long negate = (long long) (i - lptr) * (rptr - i);
                ans += total - negate;
            }
        }

        return ans;
    }
};

int main() {
    Solution sol;

    vector<int> nums = {1, 3, 9};

    auto ans = sol.extremumRatioSum(nums);
    println("{}", ans);

}
