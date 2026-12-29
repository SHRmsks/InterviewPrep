// ── Paste 1 at 11:46 ──
class Solution {
public:
vector<vector<int>> ans;
set<vector<int>> st; 
    void DFS(vector<int>& candidates, int target, vector<int>&tmp){
        if(target <0) return;
        if (target ==0) {
            if(st.count(tmp))return; 
            st.insert (tmp);
            ans.push_back(tmp);
            return;    
        }
        for (int i : candidates){
            if(target -i < 0) continue;
            tmp.push_back(i);
            DFS(candidates, target-i, tmp);
            tmp.pop_back(); 
        }
        return;

    }
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
            vector<int>tmp ; 
            DFS(candidates, target, tmp); 
            return ans; 
    }
};
