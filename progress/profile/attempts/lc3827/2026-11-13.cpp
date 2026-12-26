// ── Paste 1 at 10:08 ──
class Solution {
public:
    int countMonobit(int n) {
        int cur =1, ans =1; 
        while (cur <= n) {
          
            ans +=1; 
            cur = (cur<<1) |1; 
        }
        return ans; 
    }
};
