// ── Paste 1 at 10:56 ──
class Solution {
public:

    int snakesAndLadders(vector<vector<int>>& board) {
        deque<pair<int,int>> q; 
        vector<bool> seen(board.size() * board.size()+1 ,false); 
        q.push_back({1,0}) ;
        seen[1] = true; 
        while(!q.empty()){
            auto [x,v] = q.front(); 
            if(x== board.size() * board.size()) return v;
            q.pop_front(); 
            for (int i =1; i<=6 ;i++){
                if (x+i > board.size() * board.size()) continue; 
                int push = x+i; 
                int r_b = (push-1)/ board.size(); 
                int r = board.size()-1-r_b; 
                int c = (r_b %2) ==0? (push-1)%board.size() : board.size()-1- ((push-1)%board.size()); 
                if (board[r][c]!=-1)  push = board[r][c]; 
                if(seen[push]) continue; 
                seen[push] = true;
                q.push_back({push, v+1}); 
            }

        }
        return -1; 
    }
};
