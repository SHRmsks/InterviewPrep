// ── Paste 1 at 19:51 ──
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
unordered_map<int, int> mp;
int i =0; 
    TreeNode* Build(vector<int>& preorder, int l, int r){
        if (l>r) return nullptr; 
       
        TreeNode* n = new TreeNode(preorder[i]); 
        int idx = mp[preorder[i]];
        i++; 
        n-> left = Build (preorder, l, idx-1); 
        n-> right = Build (preorder, idx+1, r); 
        return n; 
    }
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
            for (int i =0; i< inorder.size(); i++){
                mp[inorder[i]] =i; 
            }
        return  Build(preorder, 0, preorder.size()-1); 
    }   
};
