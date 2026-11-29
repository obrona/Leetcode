class Solution:
    def findMirrorException(self, nums: list[int]) -> int:
        store = set(nums)
        for x in nums:
            xs = str(x)
            xs = xs[::-1]
            xr = int(xs)
            if xr not in store:
                return x
        return -1