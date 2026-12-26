// ── Paste 1 at 10:10 ──
class Solution {
public:
    int trap(vector<int>& height) {
        vector<int> l(height.size(), 0);
        vector<int> r(height.size(), 0); 
        int highl =0 , highr= 0, ans =0; 
        for (int i =0; i< height.size(); i++){
            highl = max(height[i], highl); 
            l[i]= highl; 
        }
         for (int i =height.size()-1; i>=0; i--){
            highr = max(height[i], highr); 
            r[i]= highr; 
        }
        for (int i =0; i< height.size(); i++){
            ans += min(l[i], r[i]) -height[i]; 
        }
        return ans; 

    }
};
