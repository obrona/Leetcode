
# 0 to k - 1 have 26 options
# k, k + 1 ... n - 1 have 25 options.

class Solution:
    def countValidStrings(self, n: int, k: int) -> int:
        t = 1
        for i in range(n):
            t = t * 26 if i < k else t * 25
            t %= int(1e9 + 7)
        return t