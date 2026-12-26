// ── Paste 1 at 20:02 ──
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> tails;
        for (int i =0; i< nums.size(); i++){
            int x =nums[i]; 
            int l =0, r =tails.size();
            while (l< r) {
                int m = l+(r-l)/2;
                if (x > tails[m] ) l=m+1; 
                else r=m; 
            }
            if (tails.size()==0 || l == tails.size()) tails.push_back(x);
            else tails [l] = x; 
        }
        return tails.size(); 
    }
};
