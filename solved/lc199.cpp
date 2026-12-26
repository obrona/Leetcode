#include <bits/stdc++.h>
using namespace std;


 
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        if (!root) return {};

        deque<TreeNode*> q;
        vector<int> out;
        q.push_back(root);

        while (!q.empty()) {
            out.push_back(q.back()->val);
            
            for (int i = q.size(); i > 0; i--) {
                auto ptr = q.front();
                q.pop_front();
                if (ptr->left) q.push_back(ptr->left);
                if (ptr->right) q.push_back(ptr->right);
            }
        }

        return out;
    }
};

int main() {
    Solution sol;
    TreeNode *root = new TreeNode(2);
    root->left = new TreeNode(1);
    root->right = new TreeNode(3);

    auto ans = sol.rightSideView(root);
    for (int x : ans) cout << x << " ";
    cout << endl;
}