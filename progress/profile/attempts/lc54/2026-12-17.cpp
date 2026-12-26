// ── Paste 1 at 10:46 ──
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int tr =0, br = matrix.size()-1, lc = 0, rc = matrix[0].size()-1; 
        vector<int> ans; 
        while(tr<=br && lc<= rc){
            for (int i= lc ;i<=rc; i++){
                ans.push_back(matrix[tr][i]);
            }
            tr++; 
            for (int i=tr ; i<= br; i++){
                ans.push_back(matrix[i][rc]); 
            }
            rc--;

            if (tr<=br){
                for (int i= rc; i>= lc; i--){
                    ans.push_back(matrix[br][i]); 
                }
                br--; 
            }
            if(lc<=rc){
                 for (int i= br; i>= tr; i--){
                    ans.push_back(matrix[i][lc]); 
                }
               lc++; 
            }
        }
        return ans; 
    }
};
