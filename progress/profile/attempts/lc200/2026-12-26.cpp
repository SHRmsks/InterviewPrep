// ── Paste 1 at 19:42 ──
class Solution {
public:
vector<pair<int, int>> dir ={{-1,0}, {1,0}, {0,1}, {0,-1}}; 
    void BFS (vector<vector<char>>& grid, int i, int j ){
        deque<pair<int, int>>q; 
        q.push_back({i, j}); 

        while(!q.empty()){
            auto [x, y] =q.front();
            q.pop_front(); 
            if (grid[x][y] == '0') continue;
            grid[x][y]= '0'; 
            for (auto& d : dir){
                int nx = x+ d.first, ny = y+ d.second; 
                if (nx>=0 && nx< grid.size() && ny>=0 && ny<grid[0].size() && grid[nx][ny] == '1'){
                    q.push_back({nx,ny}); 
                }
            }
        }
        
    }
    int numIslands(vector<vector<char>>& grid) {
        int count =0; 
        for (int i =0; i< grid.size(); i++){
            for (int j =0; j< grid[0].size(); j++){
                if (grid[i][j] =='1') {
                    BFS(grid, i, j);
                    count ++; 
                }
            }
        }
        return count; 
    }
};
