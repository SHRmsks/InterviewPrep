// ── Paste 1 at 17:07 ──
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
        vector<vector<int>> ans;
        deque<TreeNode* > q;
        if (root)
            q.push_back(root);
        bool flg = true; 
      
            while(!q.empty()){
                 int sz = q.size();
            deque<TreeNode*> currentq;
            vector<int> level(sz);

                for (int i =0; i < sz; i++){
                TreeNode* curr = q.front();
                q.pop_front();
                 flg?(level[i] = curr-> val): (level[sz-1-i] = curr ->val) ; 
                if ( curr-> left)
                currentq.push_back(curr-> left); 
                if ( curr-> right) currentq.push_back(curr-> right); 
                }
               
                   
           
               
                
            
        
              ans.push_back(level); 
            flg = !flg; 
            q= currentq;
        }

        return ans; 
    }
};
