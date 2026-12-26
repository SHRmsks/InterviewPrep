// ── Paste 1 at 18:07 ──
class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
      
     
     
        for (int i =0; i< 9; i++){
            unordered_set<char> rs;  
            for(int j =0; j<9; j++){
                    if (board[i][j] !='.'){
                        if ( rs.count(board[i][j])) return false;
                         rs.insert(board[i][j]); 
                         }
                   
            }
            
        }






            for (int i =0; i< 9; i++){
              unordered_set<char> cs;  
            for(int j =0; j<9; j++){
                      if (board[j][i] !='.'){
                        if ( cs.count(board[j][i])) return false;
                         cs.insert(board[j][i]); 
                         }
                   
            }
            
        }

            




        for (int i=0; i< 3; i++){
            for(int j =0; j <3 ;j++){
                unordered_set<char> ds;  
                for (int m=0;m< 3;m++){
                    for (int n=0; n<3; n++){
                         if (board[i*3+ m][j*3+n] !='.'){
                           if ( ds.count(board[i*3+m ][j*3+n])) return false;
                         ds.insert(board[i*3+m ][j*3+n]); 
                         }
                    }
                }
            }
        }
        return true;
    }
};
