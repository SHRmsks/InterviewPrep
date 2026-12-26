// ── Paste 1 at 09:31 ──
class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
       int one=0, zero=0, l=0, best =0;
        for(int r=0; r< num.size(); r++){
            if (nums[r]==1) one++; else zero++; 
            while(zero>k){
                if(nums[l++]==0) zero--;
            }
            best =max(best, r-l+1); 
        }
        return best; 
    }
};
class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
       int one=0, zero=0, l=0, best =0;
        for(int r=0; r< nums.size(); r++){
            if (nums[r]==1) one++; else zero++; 
            while(zero>k){
                if(nums[l++]==0) zero--;
            }
            best =max(best, r-l+1); 
        }
        return best; 
    }
};
