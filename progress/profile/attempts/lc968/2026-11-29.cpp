// ── Paste 1 at 14:14 ──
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
int cameras =0; 
    int DFS(TreeNode* node){
        if (!node) return 2;
        int l = DFS(node-> left);
        int r = DFS(node->right);
        if (l==0 || r==0) {cameras++; return 1;}
        if (l==1 || r ==1) return 2;
        return 0; 
    }
    int minCameraCover(TreeNode* root) {
        if(DFS(root)==0) return cameras+1; 

        return cameras;
    }
};
