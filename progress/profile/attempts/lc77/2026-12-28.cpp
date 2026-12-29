// ── Paste 1 at 10:31 ──
class Solution {
public:
vector<vector<int>> ans;
    void DFS(int n, int k , int i, vector<int>& tmp){
        if (tmp.size()== k){
            ans.push_back(tmp);
            return;
        } 
       
        for (int j =i; j<=n; j++){
            tmp.push_back(j);
            DFS(n, k, j+1, tmp);
            tmp.pop_back(); 
        }
    }
    vector<vector<int>> combine(int n, int k) {
        vector<int> tmp; 
        DFS(n, k, 1,  tmp); 
        return ans;
    }
};
