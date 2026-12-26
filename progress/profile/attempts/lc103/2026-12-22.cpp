// ── Paste 1 at 10:28 ──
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
        if(root)q.push_back(root);
        bool flg =true; 
        vector<vector<int>> ans; 

        while (!q.empty()){
            vector<int> arr(q.size(), 0); 
            int sz = q.size(); 
            deque<TreeNode* > nq; 
            for(int i =0; i< sz; i++){
                auto x = q.front();
                q.pop_front(); 
                if (x-> left) nq.push_back(x-> left);
                if (x-> right) nq.push_back(x-> right); 
                flg? (arr[i]=x-> val) : (arr[sz-1-i] = x-> val); 
            }
            flg = !flg; 
            ans.push_back(arr);  
            q= nq; 

        }
        return ans; 
    }
};
