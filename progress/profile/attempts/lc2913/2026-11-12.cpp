// ── Paste 1 at 14:06 ──
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        int ans =0; 

        for (int i =0; i< nums.size(); i++){
            unordered_set<int> s; 
            s.insert(nums[i]); 
            ans += s.size() *s.size(); 
            for (int j=i+1; j< nums.size(); j++){
                s.insert(nums[j]); 
                ans += s.size() *s.size(); 
            }
        }
        return ans; 
    }
};
