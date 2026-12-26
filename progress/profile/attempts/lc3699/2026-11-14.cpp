// ── Paste 1 at 11:26 ──
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        vector<vector<int>> dpUpLast(n, vector<int>(r-l+1, 0)); 
        vector<vector<int>> dpDownLast(n, vector<int>(r-l+1, 0)); 
        for (int i =0; i<= r-l; i++) {
            dpUpLast[0][i]=1; 
            dpDownLast[0][i]=1; 
        }
        for (int i= 1; i< n; i++){
            for(int j=0; j<= r-l; j++){
                for (int k = j+1; k<= r-l; k++)
                    dpDownLast[i][j] =  (dpDownLast[i][j]+ dpUpLast[i-1][k]) % (1e9+7); 
                for (int k = 0; k< j; k++)
                    dpUpLast[i][j] = (dpUpLast[i][j] + dpDownLast[i-1][k] ) %(1e9+7); 
            }
        }
        int ans=0; 
        for(int i=0; i< r-l+1; i++){
            ans+= dpUpLast[n-1][i] + dpDownLast[n-1][i]; 
        }
        return ans; 
    }
};

// ── Paste 2 at 11:29 ──
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        vector<vector<int>> dpUpLast(n, vector<int>(r-l+1, 0)); 
        vector<vector<int>> dpDownLast(n, vector<int>(r-l+1, 0)); 
        for (int i =0; i<= r-l; i++) {
            dpUpLast[0][i]=1; 
            dpDownLast[0][i]=1; 
        }
        for (int i= 1; i< n; i++){
            for(int j=0; j<= r-l; j++){
                for (int k = j+1; k<= r-l; k++)
                    dpDownLast[i][j] =  (dpDownLast[i][j]+ dpUpLast[i-1][k]) % (int)(1e9+7); 
                for (int k = 0; k< j; k++)
                    dpUpLast[i][j] = (dpUpLast[i][j] + dpDownLast[i-1][k] ) % (int)(1e9+7); 
            }
        }
        long long  ans=0; 
        for(int i=0; i< r-l+1; i++){
            ans = (ans + dpUpLast[n-1][i] + dpDownLast[n-1][i]) %(int)(1e9+7); 
        }
        return ans; 
    }
};

// ── Paste 3 at 11:37 ──
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        vector<vector<int>> dpUpLast(n, vector<int>(r-l+1, 0)); 
        vector<vector<int>> dpDownLast(n, vector<int>(r-l+1, 0)); 
        for (int i =0; i<= r-l; i++) {
            dpUpLast[0][i]=1; 
            dpDownLast[0][i]=1; 
        }
        for (int i= 1; i< n; i++){
              long long run =0; 
            for(int j=0; j<= r-l; j++){
               dpDownLast[i][j] = run; 
               run = (run+ dpUpLast[i-1][j])% (int)(1e9+7) ; 
            }
              run =0; 
              for(int j=r-l; j>=0; j--){
                dpUpLast[i][j] = run;
                 run = (run+ dpDownLast[i-1][j])% (int)(1e9+7) ; 
              }
            
        }
        long long  ans=0; 
        for(int i=0; i< r-l+1; i++){
            ans = (ans + dpUpLast[n-1][i] + dpDownLast[n-1][i]) %(int)(1e9+7); 
        }
        return ans; 
    }
};
