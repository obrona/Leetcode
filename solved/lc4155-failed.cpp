#include <bits/stdc++.h>
using namespace std;

// key here is to realise that for range AND and range GCD, the values change (only decrease)
// at most logM times.

// build a segment tree that has a query [l, r] that returns a vector of indices where the range query value
// changes.

// too bad it is still time limit exceeded.


template <typename T>
struct RangeStore {
    vector<pair<int, T>> store;
    T last;
};

template <typename T>
struct SegTree {
    int len;
    vector<T> tree;
    function<T(T, T)> f;

    SegTree(const vector<T>& arr, function<T(T, T)> f): len(arr.size()), tree(4 *len), f(f) {
        build(arr);
    }

    int left(int p) { return (p << 1) + 1; }
    int right(int p) { return (p << 1) + 2; }
    int mid(int s, int e) { return s + ((e - s) >> 1); }

    T build(const vector<T>& arr, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;
        if (s == e) return tree[p] = arr[s];

        int m = mid(s, e);
        return tree[p] = f(build(arr, left(p), s, m), build(arr, right(p), m + 1, e));
    }

    void query(int l, int r, RangeStore<T>& rs, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;
        
        if (s == e) {
            T next = f(rs.last, tree[p]);
            if (rs.last != next) {
                rs.store.emplace_back(s, next);
                rs.last = next;
            }
            return;
        }

        int m = mid(s, e);
        if (s == l && e == r) {
            T next = f(rs.last, tree[left(p)]);
            if (rs.last != next) {
                query(l, m, rs, left(p), s, m);
            }
            if (rs.last != f(rs.last, tree[right(p)])) {
                query(m + 1, r, rs, right(p), m + 1, e);
            }
            return;
        }

        if (r <= m) {
            query(l, r, rs, left(p), s, m);
        } else if (l > m) {
            query(l, r, rs, right(p), m + 1, e);
        } else {
            query(l, m, rs, left(p), s, m);
            query(m + 1, r, rs, right(p), m + 1, e);
        }
    }
};

template <typename T>
int count_same(const vector<pair<int,T>>& r1, const vector<pair<int,T>>& r2, int n) {
    assert(r1.size() > 0 && r2.size() > 0);
    assert(r1[0].first == r2[0].first);

    int idx = r1[0].first;
    T c1 = r1[0].second, c2 = r2[0].second;
    int p1 = 1, p2 = 1;
    int cnt = 0;

    while (idx < n) {
        int lim1 = (p1 < r1.size()) ? r1[p1].first : n;
        int lim2 = (p2 < r2.size()) ? r2[p2].first : n;

        if (lim1 == n && lim2 == n) {
            if (c1 == c2) {
                cnt += lim1 - idx;
            }
            break;
        }

        if (lim1 <= lim2) {
            if (c1 == c2) {
                cnt += lim1 - idx;
            }
            c1 = r1[p1].second;
            idx = lim1;
            p1++;
        } else {
            if (c1 == c2) {
                cnt += lim2 - idx;
            }
            c2 = r2[p2].second;
            idx = lim2;
            p2++;
        }
    }

    return cnt;
}

class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        vector<uint32_t> arr(nums.begin(), nums.end());
        SegTree<uint32_t> and_st(arr, bit_and<uint32_t>{});
        SegTree<uint32_t> gcd_st(arr, gcd<uint32_t, uint32_t>);
        
        long long ans = 0;
        for (int i = 0; i < nums.size(); i++) {
            vector<pair<int, uint32_t>> a1; a1.reserve(128);
            RangeStore<uint32_t> and_store = {move(a1), ~uint32_t{0}};
            vector<pair<int, uint32_t>> a2; a2.reserve(128);
            RangeStore<uint32_t> gcd_store = {move(a2), 0};

            and_st.query(i, nums.size() - 1, and_store);
            gcd_st.query(i, nums.size() - 1, gcd_store);
            ans += count_same<uint32_t>(and_store.store, gcd_store.store, nums.size());
        }

        return ans;
    }
};

int main() {
   Solution sol;
   vector<int> nums = {1, 3, 7};

   auto ans = sol.countSubarrays(nums);
   cout << ans << endl;
}