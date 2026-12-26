// ── Paste 1 at 10:47 ──
class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        deque<pair<int,int>> q; 
        q.push_back({1, 0}); 
        while(!q.empty()){
            auto [x,v] = q.front();
            q.pop_front(); 
            if(x == n*n) return v; 
            for (int i =1; i<= 6 ; i++){
                if(x+i > n*n) break; 
                int rb = (x+i-1) /n; 
                int r = n-1 -rb; 
                int c = (rb %2 ==0)? ((x+i-1) %n ) : (n-1 - (x+i-1) %n) ; 
                if (board[r][c] !=-1) q.push_back({board[r][c] , v+1}); 
                else q.push_back({x+i, v+1}); 

            } 
        }
        return -1; 
    }
};

// ── Paste 2 at 10:50 ──
class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        deque<pair<int,int>> q; 
        q.push_back({1, 0}); 
        unordered_set<int> seen;
        seen.insert(1); 
        while(!q.empty()){
            auto [x,v] = q.front();
            q.pop_front(); 
            if(x == n*n) return v; 
            for (int i =1; i<= 6 ; i++){
                if(x+i > n*n) break; 
                if (seen.count(x+i)) continue; 
                int rb = (x+i-1) /n; 
                int r = n-1 -rb; 
                int c = (rb %2 ==0)? ((x+i-1) %n ) : (n-1 - (x+i-1) %n) ; 
                if (board[r][c] !=-1) {
                    if (seen.count(board[r][c])) continue; 
                    q.push_back({board[r][c] , v+1}); 
                    seen.insert(board[r][c]);
                    }
                else q.push_back({x+i, v+1}); 

            } 
        }
        return -1; 
    }
};

// ── Paste 3 at 10:54 ──
class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        deque<pair<int,int>> q; 
        q.push_back({1, 0}); 
        unordered_set<int> seen;
        seen.insert(1); 
        while(!q.empty()){
            auto [x,v] = q.front();
            q.pop_front(); 
            if(x == n*n) return v; 
            for (int i =1; i<= 6 ; i++){
                if(x+i > n*n) break; 
                int rb = (x+i-1) /n; 
                int r = n-1 -rb; 
                int c = (rb %2 ==0)? ((x+ i-1) %n ) : (n-1 - (x+i-1) %n) ; 
                int dst = (board[r][c] !=-1)? board[r][c] : x+i; 

             
                if (seen.count(dst)) continue; 
                q.push_back({dst , v+1}); 
                    seen.insert(dst);
            
            } 
        }
        return -1; 
    }
};
