// ── Paste 1 at 10:42 ──
class Solution {
public:
int ans = INT_MAX; 
     bool DFS(vector<vector<int>>& board, int cur, int num){
        if (cur == board.size()* board.size()) {
            ans =min(ans, num);
                return true; 
        }

        int row = (cur-1)/ board.size(), col = (cur-1)%board.size(); 
        if(board[row][col] == '#') return false; 
        if (board[row][col]!= -1) {
            cur = board[row][col];
            row = (cur-1)/ board.size();
            col = (cur-1)%board.size(); 
        }
        int tmp = board[row][col]; 
        board[row][col] ='#'; 
        for (int i=1; i<=6; i++){
            if (DFS(board, cur+i, num+1)) return true; 
        }
        board[row][col] = tmp;
        return false; 
     }
    int snakesAndLadders(vector<vector<int>>& board) {
     if (DFS(board,1,0 )) return ans;
      else return -1; 
    }
};

// ── Paste 2 at 11:04 ──
class Solution {
public:

    int snakesAndLadders(vector<vector<int>>& board) {
        deque<pair<int, int> > q; 
        vector<bool> st(board.size()*board.size()+1, true);
        q.push_back({1, 0}); 
        st[1] = false; 
        while (!q.empty()){
            auto [cur, w] = q.front(); 
            q.pop_front(); 
            if (cur == board.size() * board.size()) return w; 

          
           for (int i =1; i<=6 && cur+i<=board.size()* board.size(); i++){
                int next = cur+i;
                int rBot = (next-1)/ board.size();
                int r = board.size()-1-rBot; 
                int c = (rBot%2 ==0) ? ((next-1) % board.size()) : (board.size()-1 - (next-1) % board.size());
                if (board[r][c] != -1) next = board[r][c]; 
                if (st[next]){
                    st[next] = false;
                    q.push_back({next, w+1});
                }

           }
        }
        return -1; 

    }
};
