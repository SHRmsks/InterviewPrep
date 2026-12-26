// ── Paste 1 at 10:57 ──
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        if (nums.size()==0) return {-1,-1}; 
        int l =-1, r= nums.size()-1; 
        while (l< r){
            int m =l+(r-l+1)/2; 
            if(nums[m] < target) l =m; 
            else r=m-1; 
        }

        if (nums[++l] != target) return {-1,-1}; 
        int left =l; 
       
        l =0, r=nums.size(); 
        while (l<r){
            int m = l+(r-l)/2; 
            if(nums[m] > target) r=m; 
            else l=m+1; 
        }
         
        return {left, --l}; 
    }
};

// ── Paste 2 at 11:02 ──
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        if (nums.size()==0) return {-1,-1}; 
        int l =-1, r= nums.size()-1; 
        while (l< r){
            int m =l+(r-l+1)/2; 
            if(nums[m] < target) l =m; 
            else r=m-1; 
        }

        if (l == nums.size()-1 || nums[++l] != target) return {-1,-1}; 
        int left =l; 
       
        l =0, r=nums.size(); 
        while (l<r){
            int m = l+(r-l)/2; 
            if(nums[m] > target) r=m; 
            else l=m+1; 
        }
         
        return {left, --l}; 
    }
};
