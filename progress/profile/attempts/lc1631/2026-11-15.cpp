// ── Paste 1 at 16:47 ──
```cpp
class Solution {
public:
int m =INT_MAX; 
vector<pair<int , int >> d={{0,1}, {0,-1}, {1,0},{-1,0}}; 
    void DFS(vector<vector<int>>& heights, int i, int j, int curr){
        if (i == heights.size()-1 && j == heights[0].size()-1)  m = min(curr, m); 
        for (auto& x : d){
            int ni = x.first +i, nj = x.second+ j; 
            if(ni >=0 && ni < heights.size() && nj >=0 && nj< heights[0].size() && heights[ni][nj] !=-1) {
                int tmp = heights[ni][nj]; 
                int diff = abs(heights[i][j]- tmp); 
                heights[i][j] =-1; 
                DFS(heights, ni, nj, max(diff, curr)); 
                heights[i][j] = tmp; 
            }
        } 
    }

    int minimumEffortPath(vector<vector<int>>& heights) {
        DFS(heights, 0,0, 0); 
        return m; 
    }
}; give me a hint, the -1 keeps make everythig wrong 
```

// ── Paste 2 at 16:49 ──
class Solution {
public:
int m =INT_MAX; 
vector<pair<int , int >> d={{0,1}, {0,-1}, {1,0},{-1,0}}; 
    void DFS(vector<vector<int>>& heights, int i, int j, int curr){
        if (i == heights.size()-1 && j == heights[0].size()-1)  m = min(curr, m); 
         int h = heights[i][j]; 
            heights[i][j]=-1; 

        for (auto& x : d){
            int ni = x.first +i, nj = x.second+ j; 
            if(ni >=0 && ni < heights.size() && nj >=0 && nj< heights[0].size() && heights[ni][nj] !=-1) { 
                int diff = abs(heights[ni][nj]- h); 
                DFS(heights, ni, nj, max(diff, curr)); 
            }
        } 
        heights[i][j] = h; 
    }

    int minimumEffortPath(vector<vector<int>>& heights) {
        DFS(heights, 0,0, 0); 
        return m; 
    }
};

// ── Paste 3 at 19:15 ──
class Solution {
public:

vector<pair<int , int >> d={{0,1}, {0,-1}, {1,0},{-1,0}}; 
vector<vector<bool>> seen; 
    bool DFS(vector<vector<int>>& heights, int i, int j, int m){
        if (i == heights.size()-1 && j == heights[0].size()-1)  return true; 
        
           seen[i][j] = true; 

        for (auto& x : d){
            int ni = x.first +i, nj = x.second+ j; 
            if(ni >=0 && ni < heights.size() && nj >=0 && nj< heights[0].size() && !seen[ni][nj] && abs(heights[i][j]-heights[ni][nj]) <= m) { 
               if (DFS(heights, ni, nj, m)) return true; 
            }
        } 
        return false; 
    }

    int minimumEffortPath(vector<vector<int>>& heights) {
        int l =0, r= 1e6;
        while (l< r){
            int m =l+(r-l)/2; 
            seen.assign(heights.size(), vector<bool>(heights[0].size(), false)); 
            if (DFS(heights, 0, 0, m)) r=m; 

            else l=m+1; 
        }
        return l; 
    }
};
