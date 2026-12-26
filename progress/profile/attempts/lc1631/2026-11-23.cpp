// ── Paste 1 at 13:11 ──
class Solution {
public:
vector<pair<int, int>>dir = {{1,0},{-1,0},{0,1},{0,-1}};

 bool DFS(vector<vector<int>>& heights, int i, int j, int diff, vector<vector<bool>>& st){
    if (i == heights.size()-1 && j == heights[0].size()-1) return true; 
    st[i][j] =true; 
    for (auto& d : dir){
        auto [x, y] = d; 
        int newx = x + i, newy = y+j ; 
        if (newx >=0 && newx < heights.size() && newy>=0 && newy< heights[0].size() && !st[newx][newy] && abs(heights[newx][newy] - heights[i][j]) <= diff) {
            if (DFS( heights, newx, newy, diff, st)) return true;
        } 
        
    }
    return false; 
 }
    int minimumEffortPath(vector<vector<int>>& heights) {
        int l=0, r = 1e6; 
        vector<vector<bool>> st(heights.size(), vector<bool>(heights[0].size(), false)); 
        while (l < r){
            int m = l+ (r-l)/2; 
           st.assign(heights.size(), vector<bool>(heights[0].size(), false)); 
            if(DFS(heights,0, 0, m, st))  r = m; 
            else l=m+1; 
        }
        return l; 
    }
};
