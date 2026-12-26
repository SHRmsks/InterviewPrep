// ── Paste 1 at 18:40 ──
class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int l= 0;
        int curr =0, best= 1e9; 
        for (int r=0; r< nums.size(); r++){
            curr += nums[r]; 
            while (curr >=target){
                if (r-l +1 < best) 
                    best = r-l+1;
                   
                
                curr -= nums[l]; 
                l++; 
            }
        }
        return best == 1e9? 0: best;  
    }
};
