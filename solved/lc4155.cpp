#include <bits/stdc++.h>
using namespace std;

// consider the range AND prefixes of an array. the number of times it can change is at most 32 times
// each time the AND values decreases, 1 bit becomes 0.
// for range GCD, if it changes i.e gcd(accumulated, next) != accumulated, the value is <= 1/2 * max(accumulated, next).

// so for each suffix [i + 1, n - 1] we find the compressed AND, GCD values
// we can reuse the values for suffix[i+1] to compute result for suffix[i]
// this is because if AND does not change in range [l, r]
// the prev value is x and x & arr[l] decreases it.
// when we include arr[i], new prev value is x' but x' & arr[l] = x' & arr[l:l+1] and so on.
// so it will stay the sae for range [l, r]
// this reasoning is the same for gcd.
// because prev value gcd(x, arr[l]) is a divisor of arr[l], arr[l + 1] ... arr[r]
// gcd(x', arr[l]) is also a divisor of arr[l], arr[l + 1], arr[r].

// basically gcd(arr[i], prev, arr[l]) = gcd(arr[i], gcd(prev, arr[l]))
// as gcd is associative 
// so x' | x 
// hence x' divides arr[l], arr[l + 1], ... arr[r]

// AND(arr[i], prev, arr[l]) = AND(arr[i], AND(prev, arr[l]))
// so x' bitset is a subset of x (x = AND(prev, arr[l]))
// since x is a subset of arr[l + 1], arr[l + 2] ... arr[r]
// range AND will not change for range [l, r].

long long count_same(const vector<pair<int, uint32_t>>& r1, const vector<pair<int, uint32_t>>& r2, int n) {
    if (r1.size() == 0 || r2.size() == 0) return 0;
    
    long long cnt = 0;
    int curr_idx = r1[0].first;
    uint32_t c1 = r1[0].second, c2 = r2[0].second;
    int p1 = 1, p2 = 1;

    while (curr_idx < n) {
        int lim1 = (p1 < r1.size()) ? r1[p1].first : n;
        int lim2 = (p2 < r2.size()) ? r2[p2].first : n;
        int lim = min(lim1, lim2);

        if(c1 == c2) cnt += lim - curr_idx;
        curr_idx = lim;

        if (lim == lim1) {
            if (p1 < r1.size()) c1 = r1[p1].second;
            p1++;
            
        } 

        if (lim == lim2) {
            if (p2 < r2.size()) c2 = r2[p2].second;
            p2++;
        }
    }

    return cnt;
}

vector<pair<int, uint32_t>> get_next_ranges(
    const vector<pair<int, uint32_t>>& prev_ranges, 
    const vector<uint32_t>& arr, 
    int i,
    function<uint32_t(uint32_t, uint32_t)> func
) {
    int s = i;
    uint32_t curr = arr[i];
    vector<pair<int, uint32_t>> out;

    for (auto [idx, val] : prev_ranges) {
        uint32_t next = func(curr, val);
        if (next != curr) {
            out.emplace_back(s, curr);
            s = idx;
            curr = func(curr, val);
        }
    }
    out.emplace_back(s, curr);

    return out;
}

class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        vector<uint32_t> arr(nums.begin(), nums.end());
        long long ans = 0;
        vector<pair<int, uint32_t>> and_ranges, gcd_ranges;

        for (int i = nums.size() - 1; i >= 0; i--) {
            and_ranges = get_next_ranges(std::move(and_ranges), arr, i, std::bit_and<uint32_t>{});
            gcd_ranges = get_next_ranges(std::move(gcd_ranges), arr, i, gcd<uint32_t, uint32_t>);
            ans += count_same(and_ranges, gcd_ranges, nums.size());
        }

        return ans;
    }
};

int main() {
    Solution sol;

    vector<int> nums = {2, 6, 3};

    auto ans = sol.countSubarrays(nums);
    cout << ans << endl;
}

