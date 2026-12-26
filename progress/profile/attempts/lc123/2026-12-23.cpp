// ── Paste 1 at 11:18 ──
class Solution {
public:
    int maxProfit(vector<int>& prices) {
       vector<vector<int>> dpBuy(prices.size()+1, vector<int>(3, 0)); 
       vector<vector<int>> dpSell(prices.size()+1, vector<int>(3, 0)); 
       dpBuy[0][0]= -prices[0];  
       for(int i =1; i<= prices.size();i++){
            for (int j =0; j<3 ;j++){
                dpBuy[i][j] = max (dpBuy[i-1][j], dpSell[i-1][j] - prices[i]); 
                dpSell[i][j] = max(dpSell[i][j], dpSell[i][j-1]); 
                dpSell[i][j]= max(dpBuy[i-1][j-1]+ prices[i], dpSell[i][j]); 
        }
       } 
       int ans =0;
       for (int i=0; i<3;i++){
        ans = max(ans , dpSell.back()[i]); 
       }
       return ans;
       
    }
};

// ── Paste 2 at 11:26 ──
class Solution {
public:
    int maxProfit(vector<int>& prices) {
       vector<vector<int>> dpBuy(prices.size(), vector<int>(3, -1e9)); 
       vector<vector<int>> dpSell(prices.size(), vector<int>(3, -1e9)); 
       dpBuy[0][0]= -prices[0];  
       dpSell[0][0] =0; 
       for(int i =1; i< prices.size();i++){
            dpSell[i][0] = 0; 
            dpBuy [i][0] = max(dpBuy[i-1][0],dpSell[i - 1][0] - prices[i] );
            for (int j =1; j<3 ;j++){
                dpBuy[i][j] = max (dpBuy[i-1][j], dpSell[i-1][j] - prices[i]); 
            
                dpSell[i][j]= max(dpBuy[i-1][j-1]+ prices[i], dpSell[i-1][j]); 
        }
       } 
       int ans =0;
       for (int i=0; i<3;i++){
        ans = max(ans , dpSell.back()[i]); 
       }
       return ans;
       
    }
};
