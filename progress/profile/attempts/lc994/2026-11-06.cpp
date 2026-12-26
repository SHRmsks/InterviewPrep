// ── Paste 1 at 22:17 ──
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
      
        int ans=0, total =0, n= grid.size(), m =grid[0].size(); 
        vector<pair<int, int>> dir = {{-1, 0}, {1,0}, {0,1}, {0,-1}}; 
        deque<pair<int, int>> q; 
        for (int i =0; i< n ;i++){
            for (int j=0; j< m; j++){
                if (grid[i][j]== 2) q.push_back({i, j});
                if (grid[i][j]==1) total ++; 

            }
        }
        while(total >0) {
            deque<pair<int, int>> newq; 
            total -= q.size(); 
            while(!q.empty()){
                auto [a, b] = q.pop_front(); 
                grid[a][b] =3; 
                for (auto& x: dir) {
                    int newx = a+ x.first, newy = b+ x.second; 
                    if (newx >=0 && newx < n && newy >=0 && newy<m && grid[newx][newy]!=3){
                        newq.push_back({newx, newy}); 
                        grid[newx][newy] =3; 

                    }
                }
            }
            ans ++; 
            if (newq.empty()) return ans; 
            else q= newq; 
        }


    }
};

// ── Paste 2 at 22:22 ──
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
      
        int ans=1, total =0, n= grid.size(), m =grid[0].size(); 
        vector<pair<int, int>> dir = {{-1, 0}, {1,0}, {0,1}, {0,-1}}; 
        deque<pair<int, int>> q; 
        for (int i =0; i< n ;i++){
            for (int j=0; j< m; j++){
                if (grid[i][j]== 2) q.push_back({i, j});
                if (grid[i][j]==1) total ++; 

            }
        }
        while(total >0) {
            deque<pair<int, int>> newq; 
            total -= q.size(); 
            while(!q.empty()){
                auto [a, b] = q.front(); 
                q.pop_front(); 
                grid[a][b] =3; 
                for (auto& x: dir) {
                    int newx = a+ x.first, newy = b+ x.second; 
                    if (newx >=0 && newx < n && newy >=0 && newy<m && grid[newx][newy]!=3){
                        newq.push_back({newx, newy}); 
                        grid[newx][newy] =3; 

                    }
                }
            }
            ans ++; 
            if (newq.empty() && total >0) return -1; 
            else if (newq.empty()) return ans; 
            else q= newq; 
        }
        return ans; 


    }
};

// ── Paste 3 at 22:29 ──
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
      
        int ans=0, total =0, n= grid.size(), m =grid[0].size(); 
        vector<pair<int, int>> dir = {{-1, 0}, {1,0}, {0,1}, {0,-1}}; 
        deque<pair<int, int>> q; 
        for (int i =0; i< n ;i++){
            for (int j=0; j< m; j++){
                if (grid[i][j]== 2) q.push_back({i, j});
                if (grid[i][j]==1) total ++; 

            }
        }

       
       
        while(total >0) {
            deque<pair<int, int>> newq; 
            
            while(!q.empty()){
                auto [a, b] = q.front(); 
                q.pop_front(); 
              
                for (auto& x: dir) {
                    int newx = a+ x.first, newy = b+ x.second; 
                    if (newx >=0 && newx < n && newy >=0 && newy<m && grid[newx][newy]==1){
                        newq.push_back({newx, newy}); 
                        grid[newx][newy] =2; 
                        total -- ;
                    }
                }
            }
            ans ++; 
            if (newq.empty() && total >0) return -1; 
            else if (newq.empty()) return ans; 
            else q= newq; 
        }
        return ans; 


    }
};
