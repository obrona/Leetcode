
# dfs and color red, blue, red, blue etc.

class Solution:
    def possibleBipartition(self, n: int, dislikes: list[list[int]]) -> bool:
        adj = [[] for _ in range(n)]
        for u, v in dislikes:
            adj[u - 1].append(v - 1)
            adj[v - 1].append(u - 1)

        color = [None] * n

        def dfs(v: int, c: int):
            if color[v] != None:
                return color[v] == c
            
            color[v] = c
            return all(dfs(u, not c) for u in adj[v])

        for u in range(n):
            if color[u] != None:
                continue

            res = dfs(u, 0)
            if not res:
                return False

        return True

n = 3
dislikes = [[1, 2], [1, 3], [2, 3]]

sol = Solution()
print(sol.possibleBipartition(n, dislikes))
                