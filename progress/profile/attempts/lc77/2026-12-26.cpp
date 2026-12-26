// ── Paste 1 at 14:35 ──
class Solution {
public:
    void   DFS(int i, int n, int k, vector<int>& tmp,  vector<vector<int>>& ans){
        if(tmp.size() == k) {
            ans.push_back(tmp); 
            return; 
        }
        for (int j =i; j<=n;j++){
            tmp.push_back(j); 
            DFS(j+1, n, k, tmp, ans);
            tmp.pop_back(); 
        }

    }
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> ans; 
        vector<int> tmp; 
        DFS(1, n, k, tmp,  ans); 
        return ans; 
    }
};
