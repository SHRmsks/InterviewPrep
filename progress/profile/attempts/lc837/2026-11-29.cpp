// ── Paste 1 at 15:33 ──
class Solution {
public:
    double new21Game(int n, int k, int maxPts) {
        if(k==0 || n> k-1+maxPts) return 1.0;

        vector<double> arr(n+1, 0); 
        arr[0]=1; 
        double prev = 1;
        double ans =0.0; 
        for (int i =1; i<=n ;i++){
            arr[i] = prev/maxPts;
            if (i < k)
            prev += arr[i];    
            else ans += arr[i]; 
            if (i >= maxPts && i-maxPts<k)
                prev -= arr[i-maxPts];
                    
        }
        return ans;
        
    }
};

// ── Paste 2 at 15:33 ──
class Solution {
public:
    double new21Game(int n, int k, int maxPts) {
        vector<double> arr(n+1, 0); 
        arr[0]=1; 
        int prev = 1;
        for (int i =1; i<=n ;i++){
            arr[i] = prev/maxPts;
            if (i >= maxPts)
                prev -= arr[i-maxPts];
            if (i < k)
                prev += arr[i];             
        }
        
    }
};
