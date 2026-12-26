// ── Paste 1 at 10:18 ──
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        vector<int> pre (nums.size()+1, 1); 
        vector<int> back (nums.size()+1, 1); 
       
        vector<int> ans(nums.size(), 0); 
        for (int i =0; i< nums.size(); i++){
            pre[i+1] = pre[i] * nums[i]; 
            back[nums.size()-1-i] = back[nums.size()-i] * nums[nums.size()-1-i]; 
        }
        for(int i =0; i< nums.size(); i++){
            ans[i] = pre[i] * back[i+1]; 
        }
        return ans; 
    }
};
