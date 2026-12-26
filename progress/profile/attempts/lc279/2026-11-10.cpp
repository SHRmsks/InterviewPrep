// ── Paste 1 at 10:05 ──
class Solution {
public:
    int numSquares(int n) {
        vector<int> dp (n+1, INT_MAX);
        dp[0] =0; 
        for (int i =1; i<=n; i++){
            for (int k= 1; k<=100; k++){
                if (i-k*k <0) break; 
                dp[i]= min(dp[i], dp[i-k*k]+1); 
            }
        }
        return dp[n]; 
    }
};
