// ── Paste 1 at 14:47 ──
class Solution {
public:
    double new21Game(int n, int k, int maxPts) {
       vector<double> dp(n+1,0); 
       dp[0] =1.0; 

      for (int i=0; i< k; i++){
         for(int m =1; m<= maxPts; m++) {
            if(i+ m > n)    
            break; 
        
            dp[i+m] += dp[i] * (1/(double)maxPts); 
         }
      }
      double ans =0; 
      for (int i =1; i< n+1; i++ )  ans += dp[i]; 
      return ans; 
      
    }
};

// ── Paste 2 at 14:47 ──
class Solution {
public:
    double new21Game(int n, int k, int maxPts) {
       vector<double> dp(n+1,0); 
       dp[0] =1.0; 

      for (int i=0; i< k; i++){
         for(int m =1; m<= maxPts; m++) {
            if(i+ m > n)    
            break; 
        
            dp[i+m] += dp[i] * (1/(double)maxPts); 
         }
      }
      double ans =0; 
      for (int i = k; i< n+1; i++ )  ans += dp[i]; 
      return ans; 
      
    }
};
