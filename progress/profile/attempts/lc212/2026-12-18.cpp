// ── Paste 1 at 10:55 ──
class Node{
public: 
    Node* child[26];
    bool end ;
    Node(){
        for (int i =0; i< 26; i++){
            child[i]= nullptr;
        }
        end = false; 
    }
    
};

class Solution {
public:
Node* root= new Node();
vector<pair<int, int>> dir={{1,0},{-1,0}, {0,1},{0,-1}}; 
    void  DFS(vector<vector<char>>& board, int i, int j, Node* root, string& tmp, vector<string>& ans){
        if (!root-> child[board[i][j]-'a']) return; 
        root= root-> child[board[i][j]-'a']; 
        tmp.push_back(board[i][j]); 
        if (root -> end){
            root-> end=false;
            ans.push_back(tmp);
        } 
        char old = board[i][j]; 
        board[i][j]= '#';
        for (auto& d: dir){
            auto[x, y] = d; 
            int nx = x+ i, ny = y+j;
            if(nx >=0 && nx< board.size()&& ny>=0 && ny< board[0].size() && board[nx][ny]!= '#'){
                DFS(board, nx, ny, root, tmp, ans); 
            }
        }
        board[i][j]= old;
    }
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
       vector<string> ans; 
            for (auto& x: words){
                  Node* tmp= root; 
                for (auto& c: x){
                    if (!tmp-> child[c-'a'])
                        tmp-> child[c-'a'] = new Node(); 
                    tmp = tmp-> child[c-'a']; 
                }
                tmp -> end = true;  
            }
            for (int i =0; i< board.size(); i++){
                for (int j=0; j< board[0].size(); j++){
                    string tmp ="";
                    DFS( board, i, j, root, tmp, ans); 
                }
            }
            return ans; 
    }
};

// ── Paste 2 at 10:57 ──
class Node{
public: 
    Node* child[26];
    bool end ;
    Node(){
        for (int i =0; i< 26; i++){
            child[i]= nullptr;
        }
        end = false; 
    }
    
};

class Solution {
public:
Node* root= new Node();
vector<pair<int, int>> dir={{1,0},{-1,0}, {0,1},{0,-1}}; 
    void  DFS(vector<vector<char>>& board, int i, int j, Node* root, string& tmp, vector<string>& ans){
        if (!root-> child[board[i][j]-'a']) return; 
        root= root-> child[board[i][j]-'a']; 
        tmp.push_back(board[i][j]); 
        if (root -> end){
            root-> end=false;
            ans.push_back(tmp);
        } 
        char old = board[i][j]; 
        board[i][j]= '#';
        for (auto& d: dir){
            auto[x, y] = d; 
            int nx = x+ i, ny = y+j;
            if(nx >=0 && nx< board.size()&& ny>=0 && ny< board[0].size() && board[nx][ny]!= '#'){
                DFS(board, nx, ny, root, tmp, ans); 
            }
        }
        tmp.pop_back();
        board[i][j]= old;
    }
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
       vector<string> ans; 
            for (auto& x: words){
                  Node* tmp= root; 
                for (auto& c: x){
                    if (!tmp-> child[c-'a'])
                        tmp-> child[c-'a'] = new Node(); 
                    tmp = tmp-> child[c-'a']; 
                }
                tmp -> end = true;  
            }
            for (int i =0; i< board.size(); i++){
                for (int j=0; j< board[0].size(); j++){
                    string tmp ="";
                    DFS( board, i, j, root, tmp, ans); 
                }
            }
            return ans; 
    }
};
