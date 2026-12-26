// ── Paste 1 at 11:11 ──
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
class BSTIterator {
public:
deque<TreeNode*> s; 

    void findLeft (TreeNode* root){
        while(root){
            s.push_back(root); 
            root = root-> left;
        }
        return; 
    }
    BSTIterator(TreeNode* root) {
            findLeft(root);  
    }
    
    int next() {
        TreeNode* n= s.back(); 
        s.pop_back();
        findLeft(n-> right); 
        return n->val; 
    }
    
    bool hasNext() {
        return !s.empty(); 

    }
};

/**
 * Your BSTIterator object will be instantiated and called as such:
 * BSTIterator* obj = new BSTIterator(root);
 * int param_1 = obj->next();
 * bool param_2 = obj->hasNext();
 */
