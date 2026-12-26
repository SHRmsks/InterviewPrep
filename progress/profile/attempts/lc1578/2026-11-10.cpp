// ── Paste 1 at 10:34 ──
class Solution {
public:
    int minCost(string colors, vector<int>& neededTime) {
        vector<int> dp(colors.size()+1, INT_MAX); 
        dp[0]=0; dp[1]=0;  
        for (int i =2; i <= colors.size(); i++){
           if (colors[i-1] == colors[i-2]) dp[i]= min(dp[i-1], dp[i]); 
           else dp[i] = min(dp[i], min(dp[i-1]+ neededTime[i-1], dp[i-2]+ neededTime[i-2])) ; 
        }
        return dp.back(); 
    }
};

// ── Paste 2 at 10:37 ──
If the coach finds the right idea in your paste, the rating goes back up on its own.

// ── Paste 3 at 10:37 ──
class Solution {
public:
    int minCost(string colors, vector<int>& neededTime) {
        vector<int> dp(colors.size()+1, INT_MAX); 
        dp[0]=0; dp[1]=0;  

        for (int i =2; i <= colors.size(); i++){
           if (colors[i-1] != colors[i-2]) dp[i]= min(dp[i-1], dp[i]); 
           else dp[i] = min(dp[i], min(dp[i-1]+ neededTime[i-1], dp[i-2]+ neededTime[i-2])) ; 
        }

        for(auto& x: dp) cout << x << " "; 
        return dp.back(); 
    }
};
