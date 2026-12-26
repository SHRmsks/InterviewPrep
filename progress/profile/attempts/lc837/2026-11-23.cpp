// ── Paste 1 at 10:46 ──
class Solution {
public:
    double new21Game(int n, int k, int maxPts) {
    vector<double> dp(n+1, 0);
    dp[0] =1; 
    double row = 0; 

    for (int i =1; i<=n; i++){
        if (i<= maxPts) {
            dp[i] = 1/(double)maxPts;
            row+= dp[i]; 
        }
        else {
            dp[i] = row /(double)maxPts;
            row = row - dp[i-maxPts] +dp[i];
        }
    }
   
    }
};

// ── Paste 2 at 10:53 ──
class Solution {
public:
    double new21Game(int n, int k, int maxPts) {
    vector<double> dp(n+1, 0);
    dp[0] =1; 
    double row = 1; 
    double ans=0;
    for (int i =1; i<=n; i++){
      dp[i]= row/(double)maxPts;
      if (i<k)
        row += dp[i];
      else ans +=dp[i];
        if (i-maxPts>=0 && i-maxPts< k) row -=dp[i-maxPts]; 
    }
    return ans; 
    }
};
