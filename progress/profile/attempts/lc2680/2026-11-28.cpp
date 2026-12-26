// ── Paste 1 at 22:49 ──
class Solution {
public:
    long long maximumOr(vector<int>& nums, int k) {
       

        vector<int> pre(nums.size(), 0);
        vector<int> suf(nums.size(), 0);
        for (int i =0; i< nums.size()-1; i++){
            pre[i+1]= pre[i] | nums[i];
        }

        for (int i =nums.size()-1; i>=1; i--){
            suf[i-1]= suf[i] | nums[i];
        }
        long long ans =0;
        for (int i =0; i< nums.size(); i++){
            ans = max(ans, (long long)(pre[i]| suf[i]| nums[i]<<k) );
        }
        return ans; 
    }
};

// ── Paste 2 at 22:49 ──
class Solution {
public:
    long long maximumOr(vector<int>& nums, int k) {
       

        vector<int> pre(nums.size(), 0);
        vector<int> suf(nums.size(), 0);
        for (int i =0; i< nums.size()-1; i++){
            pre[i+1]= pre[i] | nums[i];
        }

        for (int i =nums.size()-1; i>=1; i--){
            suf[i-1]= suf[i] | nums[i];
        }
        long long ans =0;
        for (int i =0; i< nums.size(); i++){
            ans = max(ans, (long long)(pre[i]| suf[i]| (long long)nums[i]<<k) );
        }
        return ans; 
    }
};
