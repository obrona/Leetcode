class Solution:
    def candyDistribution(self, numAdults: int, numChildren: int) -> int:
        numChildren += 1
        cnt = 0
        while numChildren > 0:
            x = min(numAdults, 4)
            y = min(numChildren, 8 + 4 - x)
            numAdults -= x
            numChildren -= y
            if numChildren == 0:
                break
            else:
                cnt += 1
        return cnt * 5

sol = Solution()
numAdults = 6
numChildren = 16
print(sol.candyDistribution(numAdults, numChildren))