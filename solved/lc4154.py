
# s and t are anagrams of each other
# for each character store the positions where it appear for s and t.
# for matching just match the closest eg.
# s: [1, 2, 5]
# t: [2, 3, 4]
# the minimum cost match is (1,2) (2,3) (5,4)

class Solution:
    def findPermutationDifference(self, s: str, t: str) -> int:
        store_s = dict[str, list[int]]()
        store_t = dict[str, list[int]]()

        for i, (cs, ct) in enumerate(zip(s, t)):
            if cs not in store_s:
                store_s[cs] = []
            store_s[cs].append(i)

            if ct not in store_t:
                store_t[ct] = []
            store_t[ct].append(i)

        res = 0
        for k in store_s:
            res += sum(abs(i - j) for i, j in zip(store_s[k], store_t[k]))

        return res

sol = Solution()

s = "abc"
t = "bac"

ans = sol.findPermutationDifference(s, t)
print(ans)