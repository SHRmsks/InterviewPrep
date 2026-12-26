// ── Paste 1 at 17:42 ──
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
deque<TreeNode* > stack; 
void inorder(TreeNode* root) {
        while(root){
            stack.push_back(root);
            root = root-> left; 
        }
    }
    BSTIterator(TreeNode* root) {
            inorder(root); 
    }
    

    int next() {
        TreeNode* curr = stack.back(); 
        stack.pop_back(); 
        inorder(curr-> right);
        return curr-> val; 
    }
    
    bool hasNext() {
        return !stack.empty();
    }
};

/**
 * Your BSTIterator object will be instantiated and called as such:
 * BSTIterator* obj = new BSTIterator(root);
 * int param_1 = obj->next();
 * bool param_2 = obj->hasNext();
 */
