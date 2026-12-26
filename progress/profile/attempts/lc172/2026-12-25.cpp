// ── Paste 1 at 11:04 ──
class Solution {
public:
    int trailingZeroes(int n) {
        int ans =0; 
        for (int i =1; i< n; i++){
            int x = n/ pow(5, i); 
            if (x ==0) break;
            ans += x;
        }
        return ans; 
    }
};
