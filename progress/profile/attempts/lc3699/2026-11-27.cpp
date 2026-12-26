// ── Paste 1 at 10:44 ──
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        vector<vector<int>> It(n, vector<int>(r-l+1, 0));
        vector<vector<int>> Dt(n, vector<int>(r-l+1, 0));
        for (int i =0; i<= r-l ; i++){
            It[0][i] = 1; 
            Dt[0][i] = 1; 
        }

        for (int j= 1; j< n; j++){
        for (int i =0; i<=r-l; i++){
            It[j][i] = Dt[j-1][i-1];
            Dt[j][i] = It[j-1][i-1]; 
         }
        }
        return Dt[n-1][r-l] + It[n-1][r-l];
    }
};

// ── Paste 2 at 11:30 ──
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        vector<vector<int>> It(n, vector<int>(r-l+1, 0));
        vector<vector<int>> Dt(n, vector<int>(r-l+1, 0));
        for (int i =0; i<= r-l ; i++){
            It[0][i] = 1; 
            Dt[0][i] = 1; 
        }

        for (int i =1; i< n; i++){
            long long run =0; 
            for (int j= 0; j<= r-l; j++){
                It[i][j] = run; 
                run = (run + Dt[i-1][j])%(int)(1e9+7); 
            }
           run =0; 
           for (int j = r-l; j >=0; j--){
            Dt[i][j]= run; 
            run = (run + It[i-1][j])%(int)(1e9+7); 
           }
        }
        long long ans= 0; 
        for (int i =0; i<= r-l; i++){
            ans = (ans + It[n-1][i] + Dt[n-1][i]) % (int)(1e9+7);
        }
        return ans; 
       
    }
};
