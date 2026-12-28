#include <bits/stdc++.h>
using namespace std;

// consider the balloon with the rightmost start.
// some arrow must be shot at x >= start.
// optimal to shoot at the start of the balloon.
// suppose we don't and still optimal, we can shift the arrow to start,
// because every other balloon popped by that arrow in the 'optimal' solution
// will still get poppped.

// some minor optimisation is that as we iterate right to left, we only need the 
// pos of the most recent arrow shot.

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        sort(points.begin(), points.end(), [](auto& a, auto& b) { return a[0] < b[0]; });

        long long curr = 1e14;
        int cnt = 0;
        for (auto it = points.rbegin(); it != points.rend(); it++) {
            int s = (*it)[0], e = (*it)[1];
            if (e < curr) {
                cnt++;
                curr = s;
            }
        }

        return cnt;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> points = {{10, 16}, {2, 8}, {1, 6}, {7, 12}};
    int ans = sol.findMinArrowShots(points);
    cout << ans << endl;
}