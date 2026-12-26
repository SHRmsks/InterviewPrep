// ── Paste 1 at 10:49 ──
class Node{
public: 
    Node* child[26];
    bool end; 
    Node(){
        for (int i =0; i< 26; i++) child[i] = nullptr;
        end = false; 
    }
};
class Solution {
public:
Node* root  =new Node(); 
vector<string> ans; 
vector<pair<int, int>> dir = {{-1,0},{1,0}, {0,-1}, {0,1}}; 
    void DFS(vector<vector<char>>& board,int i , int j, Node* n, string& s){
        if (!n-> child[board[i][j]-'a']) return; 
        n = n-> child[board[i][j]-'a']; 
       
        char old  = board[i][j]; 
        s.push_back(board[i][j]);
        if (n-> end) {
            ans.push_back(s);
            n-> end = false; 
        }
        board[i][j]= '#'; 
      

        for (auto& d : dir){
            auto [x, y] = d; 
            int ni = x+ i, nj = j+ y;
           
            if (ni >=0 && ni< board.size() && nj>=0 && nj < board[0].size() && board[ni][nj]!='#') {
                    if (n-> child[board[ni][nj]-'a']) {
                        DFS(board, ni ,nj, n, s); 
                    }
            }
        }
        s.pop_back();
        board[i][j]= old; 
        return; 
    }
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        for (auto& w: words){
            Node* tmp = root; 
            for (char c: w){
                if (!tmp-> child[c-'a'])
                tmp -> child[c-'a'] = new Node(); 
                tmp = tmp -> child[c-'a']; 
            }
            tmp -> end = true; 
        }
        for (int i =0; i< board.size(); i++){
            for (int j =0; j< board[0].size(); j++){
                string s= "";
                DFS(board, i , j , root, s); 
            }
        }
        return ans; 
    }
};
