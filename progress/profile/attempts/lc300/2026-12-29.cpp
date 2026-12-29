// ── Paste 1 at 10:40 ──
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> tails;
        for(int i : nums){
            int l=0, r=tails.size()-1;
            while (l<=r){
                int m = l+(r-l)/2; 
                if (tails[m] < i) l=m+1;
                else r=m-1;
            }
           
            if (tails.size()==0 || l == tails.size()) tails.push_back(i);
            else tails[l] = i;
        }
        return tails.size(); 
    }
};
