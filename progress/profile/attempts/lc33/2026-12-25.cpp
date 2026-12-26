// ── Paste 1 at 10:20 ──
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int l=0, r= nums.size()-1; 
        while (l<=r){
            int m = l+(r-l)/2; 
            if(nums[m]== target) return m;
            if(nums[m]> nums[r]){
                if(nums[l]<= target && target < nums[m]) r=m-1; 
                else l=m+1; 
            }
            else {
                if(nums[r]>= target&& target > nums[m]) l=m+1; 
                else r=m-1; 
            }
        }
        return  -1;
    }
};
