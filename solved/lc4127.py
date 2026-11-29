from functools import cache

# just dp.
# problem is the digital billboard.
# can improve O(nlogn) to O(n) by precomputing the next available city index first.

# dp(i: int, b: int) means max revenue when building billboard from positions[i:].
# if b is true we can build a digital billboard at i.
# but the problem with this approach is that when we decide to build a digital billboard
# we don't know if the left distance to the previously built billboard is sufficient.

# another way is to iterate over all i in range(n).
# assume city i is the digital billboard.
# then we have 2 dp prefix_dp(i: int) and suffix_dp(i: int).

class Solution:
    def maxRevenue(self, positions: list[int], revenue: list[int], gap: int, boost: int) -> int:
        N = len(positions)
        next_city_idx = [N] * N
        next_digital_city = [N] * N
        prev_city_idx = [-1] * N
        prev_digital_city = [-1] * N

        for i in range(N - 2, -1 , -1):
            p1 = next_city_idx[i + 1]
            while p1 - 1 >= 0 and positions[p1 - 1] - positions[i] >= gap:
                p1 -= 1
            next_city_idx[i] = p1

            p2 = next_digital_city[i + 1]
            while p2 - 1 >= 0 and positions[p2 - 1]  - positions[i] >= 2 * gap:
                p2 -= 1
            next_digital_city[i] = p2

        for i in range(1, N):
            p1 = prev_city_idx[i - 1]
            while p1 + 1 < N and positions[i] - positions[p1 + 1] >= gap:
                p1 += 1
            prev_city_idx[i] = p1

            p2 = prev_digital_city[i - 1]
            while p2 + 1 < N and positions[i] - positions[p2 + 1] >= 2 * gap:
                p2 +=1
            prev_digital_city[i] = p2

        @cache
        def prefix_dp(i: int) -> int:
            if i < 0:
                return 0
            return max(prefix_dp(i - 1), revenue[i] + prefix_dp(prev_city_idx[i]))

        @cache
        def suffix_dp(i: int) -> int:
            if i >= N:
                return 0
            return max(suffix_dp(i + 1), revenue[i] + suffix_dp(next_city_idx[i]))

        no_digital = suffix_dp(0)
        has_digital = max(prefix_dp(prev_digital_city[i]) + boost * revenue[i] + suffix_dp(next_digital_city[i]) for i in range(N))
        return max(no_digital, has_digital)

            
        

sol = Solution()

positions = [1, 3, 5]
revenue = [2, 3, 2]
gap = 2
boost = 2

ans = sol.maxRevenue(positions, revenue, gap, boost)
print(ans)

          