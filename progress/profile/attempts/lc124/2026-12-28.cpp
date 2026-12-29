// ── Paste 1 at 12:09 ──
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
int best = -1e9;
    int helper(TreeNode* root){
        if (!root) return 0; 
        int left = max(0, helper(root -> left)); 
        int right = max(0, helper(root -> right));
        int r = max(left, right) ;
    best = max (best, max(r, left +right)+ root ->val); 
        return r+root -> val; 
    }
    int maxPathSum(TreeNode* root) {
        helper(root); 
        return best; 
    }
};
