#include <bits/stdc++.h>
using namespace std;

// quite a difficult problem.
// need a special segment tree that stores a / b.
// range update numerator or denominator.
// op1: for range [l, r] set all numerator to value a
// op2: for range [l, r] set all denominator to value b
// op3: range sum a / b for all i in [l, r]

// use monotonic stack to find for each index i, the 1st index to the left s.t arr[j] > arr[i]
// and also 1st index to the left s.t arr[j] < arr[i].
// if arr[i - 1] = arr[i], no need to update anything.
// if arr[i - 1] < arr[i], use the mono stack result to find the 1st index to the left that is greater than arr[i].
// to range numerator update.
// if arr[i - 1] > arr[i], use mono stack result to find the 1st index to the left that is lesser than arr[i].

struct Store {
    int len;
    double reciprocal_sum = 0.0;
    double numerator_sum = 0.0;
    double su = 0.0;
};


struct Update {
    optional<double> numer;
    optional<double> denom;
};

void push_down(Store& store, Update& child, const Update& update) {
    if (update.numer) {
        double val = update.numer.value();
        store.numerator_sum = val * store.len;
        store.su = val * store.reciprocal_sum;
        child.numer = val;
    } 

    if (update.denom) {
        double val = update.denom.value();
        store.reciprocal_sum = store.len * 1.0 / val;
        store.su = store.numerator_sum / val;
        child.denom = val;
    }
}

void pull_up(Store& parent, const Store& left, const Store& right) {
    parent.numerator_sum = left.numerator_sum + right.numerator_sum;
    parent.reciprocal_sum = left.reciprocal_sum + right.reciprocal_sum;
    parent.su = left.su + right.su;
}

struct SegTree {
    int len;
    vector<Update> updates;
    vector<Store> tree;

    SegTree(int len): len(len), updates(4 * len), tree(4 * len) {
        init(0, 0, len - 1);
    }

    int left(int p) { return (p << 1) + 1; }

    int right(int p) { return (p << 1) + 2; }

    int mid(int s, int e) { return s + ((e - s) >> 1); }

    void init(int p, int s, int e) {
        tree[p].len = e - s + 1;
        if (s == e) return;
        
        int m = mid(s, e);
        init(left(p), s, m);
        init(right(p), m + 1, e);
    }

    void range_update_numer(int l, int r, double val, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;

        Store &store = tree[p];
        Update &update = updates[p];
        if (s == l && e == r) {
            store.numerator_sum = val * (e - s + 1);
            store.su = val * store.reciprocal_sum;
            update.numer = val;
            return;
        }

        push_down(tree[left(p)], updates[left(p)], update);
        push_down(tree[right(p)], updates[right(p)], update);
        update = {};
        int m = mid(s, e);
        if (r <= m) {
            range_update_numer(l, r, val, left(p), s, m);
        } else if (l > m) {
            range_update_numer(l, r, val, right(p), m + 1, e);
        } else {
            range_update_numer(l, m, val, left(p), s, m);
            range_update_numer(m + 1, r, val, right(p), m + 1, e);
        }
        pull_up(store, tree[left(p)], tree[right(p)]);
    }

    void range_update_denom(int l, int r, double val, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;

        Store &store = tree[p];
        Update &update = updates[p];
        if (s == l && e == r) {
            store.reciprocal_sum = store.len * 1.0 / val;
            store.su = store.numerator_sum / val;
            update.denom = val;
            return;
        }

        push_down(tree[left(p)], updates[left(p)], update);
        push_down(tree[right(p)], updates[right(p)], update);
        update = {};
        int m = mid(s, e);
        if (r <= m) {
            range_update_denom(l, r, val, left(p), s, m);
        } else if (l > m) {
            range_update_denom(l, r, val, right(p), m + 1, e);
        } else {
            range_update_denom(l, m, val, left(p), s, m);
            range_update_denom(m + 1, r, val, right(p), m + 1, e);
        }
        pull_up(store, tree[left(p)], tree[right(p)]);

    }

    void set_index(int i, double x) {
        range_update_numer(i, i, x);
        range_update_denom(i, i, x);
    }

    double range_sum(int l, int r, int p = 0, int s = 0, int e = -1) {
        if (e == -1) e = len - 1;

        Store &store = tree[p];
        Update &update = updates[p];
        if (s == l && e == r) {
            return store.su;
        }

        push_down(tree[left(p)], updates[left(p)], update);
        push_down(tree[right(p)], updates[right(p)], update);
        update = {};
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

vector<int> first_left_greater(const vector<int>& nums) {
    vector<int> out(nums.size(), -1);
    vector<pair<int,int>> stack; // {idx, val}
    for (int i = static_cast<int>(nums.size()) - 1; i >= 0; i--) {
        while (!stack.empty()) {
            auto [idx, val] = stack.back();
            if (val < nums[i]) {
                out[idx] = i;
                stack.pop_back();
            } else break;
        }
        stack.emplace_back(i, nums[i]);
    }
    return out;
}

vector<int> first_left_smaller(const vector<int>& nums) {
    vector<int> out(nums.size(), -1);
    vector<pair<int,int>> stack; // {idx, val}
    for (int i = static_cast<int>(nums.size()) - 1; i >= 0; i--) {
        while (!stack.empty()) {
            auto [idx, val] = stack.back();
            if (val > nums[i]) {
                out[idx] = i;
                stack.pop_back();
            } else break;
        }
        stack.emplace_back(i, nums[i]);
    }
    return out;
}

class Solution {
public:
    double extremumRatioSum(vector<int>& nums) {
        SegTree st(nums.size());
        auto left_greater = first_left_greater(nums);
        auto left_smaller = first_left_smaller(nums);

        double res = 1.0;
        st.set_index(0, nums[0]);

        for (int i = 1; i < nums.size(); i++) {
            st.set_index(i, nums[i]);
            
            if (nums[i - 1] < nums[i]) {
                auto lim = left_greater[i];
                st.range_update_numer(lim + 1, i - 1, nums[i]);
            } else if (nums[i - 1] > nums[i]) {
                auto lim = left_smaller[i];
                st.range_update_denom(lim + 1, i - 1, nums[i]);
            }

            res += st.range_sum(0, i);
        }

        return res;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1, 3, 2};

    auto ans = sol.extremumRatioSum(nums);
    println("{}", ans);
}

