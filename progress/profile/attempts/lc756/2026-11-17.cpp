// ── Paste 1 at 10:04 ──
class Solution {
public:
    unordered_map<string, bool> memo; 
    bool DFS(string& b,  unordered_map<string, vector<char>>& mp, string& curr, int idx){
        if(memo.count(b)) return memo[b]; 
        if(b.size() ==1) {
            memo[b] = true; 
            return true; 
            }
        if (idx >= b.size()) {
            memo[b] = false; 
            return false;  
        }
        if (idx == b.size()-1){
            string tmp = b; 
            string tmp1 = curr; 

            b = tmp1;
            curr = ""; 
            if(DFS(b, mp, curr,0)) {
                memo[tmp] =true; 
                return true; 
            }
            else{
                curr = tmp1 ;
                b= tmp; 
                return false; 
            }
        }
        string tmp = {b[idx], b[idx+1]};
        for (auto&c : mp[tmp]){
            curr.push_back(c); 
            if (DFS(b, mp, curr, idx+1)){
                memo[b]= true; 
                return true;
            }
            curr.pop_back(); 
        }
        
        return false; 

    }
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        unordered_map<string, vector<char> > mp; 
        for (auto&x : allowed){
            string t = {x[0],x[1]};
          if(  !mp.count(t) ) mp[t]= {};
          mp[t].push_back(x[2]); 
        }
        string curr = "";
        return DFS(bottom,  mp, curr, 0); 
    }  
};
