// ── Paste 1 at 10:37 ──
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int l=0, r=nums.size(), first =0;
        while (l<r){
            int m =l+ (r-l)/2;
            if (nums[m]<target) l=m+1; 
            else r=m;  
        }
        
        if (l==nums.size() || nums[l] != target ) return {-1,-1};
        first =l; 
        l=-1; r = nums.size()-1; 
        while (l <r){
            int m = l+ (r-l+1)/2;
            if (nums[m]>target) r= m-1;
            else l= m;
        }
        return {first, l};
    }
};
