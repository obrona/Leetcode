import functools

# IDEA
# The expression is a sum of signed powers of x:
#     a*x^k +/- b*x^(k-1) +/- ... +/- d*x^0
# Mixing * and / in one term is pointless. x^0 = 1 is written as x/x.
#
# For a target t, find the largest p with x^p <= t, and let y = x^p.
# Write t = a*y + r (a, r = divmod(t, y)) and let b = a + 1.
#
#   0 ---- y ---- 2y ---- ... ---- a*y --t-- b*y ---- ... ---- x*y = x^(p+1)
#                                     |<r>|<y-r>|
#
# Pick an anchor next to t:
#   A (below): build a*y, then ADD r
#   B (above): build b*y, then SUBTRACT y - r
# The leftover (r or y - r) is solved recursively.
#
# Each anchor m*y (m = a or b) can be built in two ways:
#   from the left:  y + y + ... + y            (m copies)
#                   cost = m*p - 1
#   from the right: x^(p+1) - y - ... - y      (x - m copies)
#                   cost = p + (x - m)*p
#
# Total = min(left, right) + 1 (joining operator) + dfs(leftover)
#
# BASE CASES
#   t = x^p: p - 1 operators
#   t < x:   x/x + x/x + ...      cost 2*t - 1
#            x - x/x - x/x - ...  cost 2*(x - t)
#
# WHY r = 0 WORKS
#   dfs(0) returns -1, which cancels the "+ 1" for the joining operator.
#
# WHY IT TERMINATES
#   Every recursive call is on a smaller number, so there are no cycles.
#
# EXAMPLE: x = 3, t = 19  (y = 9, a = 2, r = 1)
#   A: 18 + 1  ->  3 + 1 + 1 = 5
#   B: 27 - 8  ->  2 + 1 + 3 = 6
#   Answer 5: 3*3 + 3*3 + 3/3

class Solution:
    def leastOpsExpressTarget(self, x: int, target: int) -> int:
        @functools.cache
        def dfs(target: int) -> int:
            if target < x:
                return min(2 * target - 1, 1 + 2 * (x - target) - 1)

            p = 0
            while pow(x, p + 1) <= target:
                p += 1

            y = pow(x, p)
            if y == target:
                return p - 1

            a, r = divmod(target, y)
            b = a + 1


            costA_first = a * p - 1
            costA_second = (p) + 1 + ((x - a) * p - 1)
            costA = min(costA_first, costA_second) + 1 + dfs(r)

            costB_first = (b * p - 1)
            costB_second = (p) + 1 + ((x - b) * p - 1)
            costB = min(costB_first, costB_second) + 1 + dfs(b * y - target)

            return min(costA, costB)


        return dfs(target)

sol = Solution()
x = 2
target = 10125026
ans = sol.leastOpsExpressTarget(x, target)
print(ans)
            
            
            
