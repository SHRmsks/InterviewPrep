// ── Paste 1 at 11:35 ──
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int l=0, r= nums.size()-1; 
        while (l< r){
            int m = l +(r-l)/2; 
            if(nums[m]== target) return m; 
            if(nums[m] > nums[r]) {
                if(nums[m] > target > nums[l]) r=m-1; 
                else l=m; 
            } else{
                if (nums[m] < target < nums[r]) l=m+1;
                else r=m; 
            }
        }
        return -1; 
    }
};

// ── Paste 2 at 11:35 ──
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int l=0, r= nums.size()-1; 
        while (l<= r){
            int m = l +(r-l)/2; 
            if(nums[m]== target) return m; 
            if(nums[m] > nums[r]) {
                if(nums[m] > target && target >= nums[l]) r=m-1; 
                else l=m+1; 
            } else{
                if (nums[m] < target && target <= nums[r]) l=m+1;
                else r=m-1; 
            }
        }
        return -1; 
    }
};
