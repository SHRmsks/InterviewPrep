// ── Paste 1 at 23:00 ──
class Solution {
public:
vector<pair<int, int>> dir= {{0,1},{0,-1}, {1,0},{-1,0}}; 
    int orangesRotting(vector<vector<int>>& grid) {
      deque<pair<int, int>>q; 
        for (int i =0; i< grid.size(); i++){
            for (int j =0; j< grid[0].size(); j++){
                if (grid[i][j] == 2) q.push_back({i, j}); 
            }
        }
        int ans =0; 
        while (true){
             deque<pair<int, int>> nq; 
         while (!q.empty()){
           
            auto [x, y] = q.front(); 
            q.pop_front(); 
            for (auto& d :dir){
                auto [dx, dy] = d; 
                int nx = dx+ x, ny=dy+y; 
                if (nx >=0 && nx< grid.size() && ny>=0 && ny< grid[0].size() && grid[nx][ny]==1){
                    nq.push_back({nx, ny});
                    grid[nx][ny] = 2;
                } 
            }
        }
            if (nq.empty()) break;
            else {
                q= nq;
                ans++; 
            }
        }


        for (int i =0; i< grid.size(); i++){
            for (int j =0; j< grid[0].size(); j++){
                if (grid[i][j] == 1) return -1; 
            }
        }
        return ans ;

        
    }
};
