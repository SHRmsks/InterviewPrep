// ── Paste 1 at 11:30 ──
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
       vector<int> dp(amount+1, 1e9);
        dp [0]=0;
        for (int i=1; i<= amount; i++){
            for(int x: coins){
                if (i-x <0) continue;
               
               dp[i]= min(dp[i-x]+1, dp[i]); 
            }
        }
        return dp.back() == 1e9? -1 : dp.back();
    }
};
