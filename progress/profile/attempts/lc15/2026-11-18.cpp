// ── Paste 1 at 10:11 ──
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> ans ;
        sort(nums.begin(), nums.end()); 
        for (int i =0; i <nums.size()-2 ;i++){
            if (i>0 && nums[i]== nums[i-1]) continue; 
            int j =i+1, k = nums.size()-1, t = -nums[i];
            while (j< k){
                if (nums[j]+ nums[k] == t) {
                    ans .push_back({nums[i], nums[j], nums[k]}); 
                    while(++j>0 && nums[j] == nums[j-1] && j<k ) continue;
                    while(--k < nums.size() && nums[k] == nums[k+1] && j<k ) continue; 
                }
                else if (nums[j]+ nums[k] >t) k--;
                else j++; 
            } 
        }
        return ans; 
    }
};
