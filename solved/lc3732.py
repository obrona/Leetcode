# case 1: new number is positive
# so we either have 2 remaining +ve or 2 -ve number

# case 2: new number is neg
# so we have 1 +ve and 1 -ve number.

# since we can replace with int(1e5) or -int(1e5) and the range of numbers available initially
# is in [3, int(1e5)] we always replace.

class Solution:
    def maxProduct(self, nums: list[int]) -> int:
        negs = []
        poss = []

        def add_neg(x: int):
            negs.append(x)
            negs.sort()
            if len(negs) > 2:
                negs.pop()

        def add_pos(x: int):
            poss.append(x)
            poss.sort(reverse=True)
            if len(poss) > 2:
                poss.pop()


        for x in nums:
            if x < 0:
                add_neg(x)
            else:
                add_pos(x)

        case1 = 0
        if len(negs) == 2:
            case1 = max(case1, int(1e5) * negs[0] * negs[1])
        if len(poss) == 2:
            case1 = max(case1, int(1e5) * poss[0] * poss[1])

        case2 = 0
        if len(negs) >= 1 and len(poss) >= 1:
            case2 = max(case2, -int(1e5) * negs[0] * poss[0])

        return max(case1, case2)

sol = Solution()
nums = [-5, 7, 0]
ans = sol.maxProduct(nums)
print(ans)
