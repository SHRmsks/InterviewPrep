// ── Paste 1 at 09:40 ──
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
    int idx =0; 
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        if (preorder.size()==0|| idx == preorder.size()) return nullptr;  
        TreeNode* root = new TreeNode(preorder[i++]);
        TreeNode* child = bstFromPreorder(preorder); 
        if (child == nullptr) return root;
        if (child-> val <= root -> val) root-> left = child;
        else root -> right = child;
        return root; 
    }
};

// ── Paste 2 at 10:27 ──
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
    int idx =0; 
    TreeNode* build ( int val, vector<int>& preorder){
       if (idx >= preorder.size() ||preorder[idx] > val) return nullptr;    
       TreeNode* root = new TreeNode(preorder[idx++]); 
       
       root -> left = build( root -> val, preorder); 
       root-> right = build(val, preorder);
       return root; 


    }
    TreeNode* bstFromPreorder(vector<int>& preorder) {

      return build(INT_MAX, preorder);   
    }
};
