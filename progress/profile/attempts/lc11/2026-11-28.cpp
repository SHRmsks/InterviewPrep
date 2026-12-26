// ── Paste 1 at 10:16 ──
class Solution {
public:
    int maxArea(vector<int>& height) {
        int l =0 , r =height.size()-1, ans = 0; 
        while (l <r){
            if (height[l]< height[r]) {
               ans = max(ans,  height[l] * (r-l) ); 
                l++; 
            }
            else if (height[l]> height[r]){
                ans = max(ans, height[r]* (r-l) ); 
                r--; 
            }
            else {
                ans = max(ans, height[r]* (r-l));
                r--;
                l++; 
            }
        }
        return ans; 
    }   
};
