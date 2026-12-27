# binary search the max level

class Solution:
    def maxLevel(self, x: int, fastRate: int, slowRate: int, t: int) -> int:
        def helper(s: int, e: int) -> int:
            if e <= 70:
                return (e - s) * fastRate
            elif s >= 70:
                return (e - s) * slowRate
            else:
                return (70 - s) * fastRate + (e - 70) * slowRate

            return cnt
        
        s = x
        e = 100
        while s < e:
            m = (s + e + 1) // 2
            time = helper(x, m)
            if time > t:
                e = m - 1
            else:
                s = m

        return s

sol = Solution()

x = 1
fastRate = 1
slowRate = 1
t = 1

ans = sol.maxLevel(x, fastRate, slowRate, t)
print(ans)

            