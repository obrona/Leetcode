/*
 *
 * Idea: chains of replacements (a linked list per original position)
 * ------------------------------------------------------------------
 * Each position in nums starts with a value. Every operation that touches
 * that position replaces its current value with a new one, so the history
 * of one position forms a chain:
 *
 *     nums[i] -> v1 -> v2 -> ... -> final value
 *
 * The answer for position i is the value at the end of its chain.
 *
 * Data structures
 *   - store    : one Node per original element of nums. These are the chain
 *                heads, kept in the original order so the answer comes out
 *                in the right order.
 *   - frontier : maps a value that is currently in the array to the node at
 *                the tail of its chain. Its keys are always exactly the
 *                values currently in nums.
 *   - dp_store : memo for "final value reachable from this node".
 *
 * Step 1 - build the heads
 *   Make a Node for every nums[i], push it into store and record
 *   frontier[nums[i]] = that node.
 *
 * Step 2 - apply the operations ({old, new})
 *   - Find the tail node holding `old` in frontier (it must exist).
 *   - Make a new Node(new), link tail->next = it, and record
 *     frontier[new] = that node.
 *   - Remove `old` from frontier, since it is no longer in the array.
 * 
 *
 * Step 3 - read the answers
 *   For each head in store, dp follows `next` pointers until a node with no
 *   next and returns its value. That value is the final value at that
 *   position.
 *
 * Example 2: nums = [1, 2], ops = {1,3}, {2,1}, {3,2}
 *   chain of position 0: 1 -> 3 -> 2   => 2
 *   chain of position 1: 2 -> 1        => 1
 *   output: [2, 1]
 *
 * Complexity
 *   Time  : O(n + m). Each operation is O(1) on average and each node is
 *           visited once in step 3.
 *   Space : O(n + m) for the nodes and the hash maps.
 *
 */

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    shared_ptr<Node> next;

    Node(int x): val(x) {}
};

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        vector<shared_ptr<Node>> store;
        unordered_map<int, Node*> frontier;
        unordered_map<Node*, int> dp_store;
        vector<int> out;

        for (int i = 0; i < nums.size(); i++) {
            store.push_back(make_shared<Node>(nums[i]));
            frontier[nums[i]] = store.back().get();
        }

        for (auto& op : operations) {
            auto it1 = frontier.find(op[0]);
            assert(it1 != frontier.end());

            auto it2 = frontier.find(op[1]);
            if (it2 != frontier.end()) {
                it1->second->next = shared_ptr<Node>(it2->second);
                frontier.erase(it1);
            } else {
                auto next = make_shared<Node>(op[1]);
                it1->second->next = next;
                frontier.erase(it1);
                frontier[op[1]] = next.get();
            }   
        }

        function<int(Node*)> dp = [&] (Node* n) {
            if (dp_store.contains(n)) return dp_store[n];
            return (n->next) ? dp_store[n] = dp(n->next.get()) : n->val;
        };

        for (auto& ptr : store) {
            out.push_back(dp(ptr.get()));
        }

        return out;
    }
};

int main() {
    vector<int> nums = {1, 2};
    vector<vector<int>> operations = {{1, 3}, {2, 1}, {3, 2}};

    Solution sol;
    auto ans = sol.arrayChange(nums, operations);
    for (int x : ans) cout << x << " ";
    cout << endl;
}