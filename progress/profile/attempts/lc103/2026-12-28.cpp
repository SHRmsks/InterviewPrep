// ── Paste 1 at 10:45 ──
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
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        deque<TreeNode*> q;
        bool lr =true;
        vector<vector<int>> ans; 
        if (root)
            q.push_back(root); 
        while (!q.empty()){
            int sz = q.size(); 
            vector<int> tmp(sz,0); 
            for (int i =0; i< sz;i++){
                TreeNode* n = q.front();
                if (lr){
                     tmp[i] = n-> val;
                    
                }else{
                    tmp[sz-1-i] = n->val;
                    
                }
                q.pop_front();
                if (n -> left) q.push_back(n-> left);
                if (n -> right) q.push_back(n-> right);
                    
            }
        
            lr =!lr; 
            ans.push_back(tmp); 
        }
        return ans;
    }
};
