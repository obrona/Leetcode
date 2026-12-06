
# LC 4132. Valid Prefix Sum Rearrangement
#
# Notation: P[t] = nums[0] + ... + nums[t] (prefix sum up to and including t).
#
# Key observation
# ---------------
# All nums[i] >= 1, so prefix sums are strictly increasing. Hence at most one
# index i has P[i] == k. If none does, nums is already valid. Otherwise let i be
# that index and x = nums[i]. We have P[i-1] = k - x < k, and P[t] > k for t > i.
#
# Impossible cases
# ----------------
# 1. i == n - 1: the total sum is k, and the last prefix is always the total.
# 2. All elements equal x: every arrangement is the same array.
#
# Case A: some j > i has nums[j] = y != x
# ---------------------------------------
# Swap nums[i] and nums[j]. (Every element strictly between i and j equals x, so
# the code's 3-way rotation is the same as this swap.)
#   - P[t] for t < i is unchanged, so still < k.
#   - New P[i] = k - x + y != k.
#   - New P[i+1] >= k - x + y + x = k + y > k, and later prefixes only grow.
#
# Case B: nums[i:] are all x, but some j < i has nums[j] = y != x
# ---------------------------------------------------------------
# (Take j as the nearest such index to the left of i.) Swap nums[j] with
# nums[i+1], which exists since i < n - 1. This moves x into position j and y to
# position i+1, so every prefix P[t] with j <= t <= i shifts by (x - y):
#   - t < j: unchanged, still < k.
#   - j <= t < i: originally P[t] <= P[i-1] = k - x, so the new value is
#     <= k - x + (x - y) = k - y < k.
#   - t = i: new P[i] = k + x - y != k since x != y.
#   - t = i+1: new P[i+1] = (k + x - y) + y = k + x > k, and later ones only grow.
#
# Complexity: O(n) time, O(1) extra space.

class Solution:
    def rearrangeArray(self, nums: list[int], k: int) -> list[int]:
        _sum = 0
        for i, x in enumerate(nums):
            _sum += x

            if _sum == k:
                if i == len(nums) - 1:
                    return []

                j = i + 1
                while j < len(nums):
                    if nums[j] != x:
                        break
                    j += 1
                
                if j != len(nums):
                    if j == i + 1:
                        nums[i], nums[i + 1] = nums[i + 1], nums[i]
                    else:
                        nums[i], nums[i + 1], nums[j] = nums[j], nums[i], nums[i + 1]
                    return nums

                else:
                    # nums[i:] consist of the same value only.
                    j = i - 1
                    while j > -1:
                        if nums[j] != x:
                            break
                        j -= 1
                    
                    if j != -1:
                        nums[j], nums[i + 1] = nums[i + 1], nums[j]
                        return nums
                    else:
                        return []

        return nums

sol = Solution()
nums = [1,2,3]
k = 6

print(sol.rearrangeArray(nums, k))