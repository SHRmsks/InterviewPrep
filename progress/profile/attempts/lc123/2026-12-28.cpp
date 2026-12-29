// ── Paste 1 at 11:59 ──
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        vector<vector<int>> dp_sell(prices.size(), vector<int>(3, -1e9)); 
         vector<vector<int>> dp_buy(prices.size(), vector<int>(3, -1e9)); 
      
         dp_sell[0][0] =0 ;
         dp_buy[0][0] = -prices[0]; 
        for (int i =1; i <prices.size() ;i++){
            dp_buy[i][0] = dp_sell[i-1][0]-prices[i]; 
            for(int j =1; j< 3; j++){
                dp_buy[i][j] = max(dp_sell[i-1][j]-prices[i], dp_buy[i-1][j]);
                dp_sell[i][j] =max(dp_sell[i-1][j], dp_buy[i-1][j-1] + prices[i]); 
            }
        }
        int ans =0; 
        for (int i =0; i< 3; i++){
            ans = max(ans, max(dp_sell.back()[i], max(dp_buy.back()[i])));
        }
        return ans; 
    }
};

// ── Paste 2 at 12:00 ──
        for (int i =1; i <prices.size() ;i++){
