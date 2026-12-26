// ── Paste 1 at 17:23 ──
class Solution {
public:
    bool DFS(string& s,unordered_map<string, vector<char>>& mp, int i,  string& st){
        if (s.size()<=1) return true; 
        if (i == s.size()) {
            string tmp = st; 
            st = ""; 
           if ( DFS(tmp, mp, 0, st) ) return true;
           else {
              st= tmp; 
             return false; 
           }
        }
     
        if (!mp.count({s[i],s[i+1]})) return false; 
        for (auto c: mp[{s[i],s[i+1]}]){
            st.push_back(c); 
            if ( DFS(s, mp, i+1, st) ) return true;
            else 
                st.pop_back(); 
        }
            return false; 
    }
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        unordered_map <string, vector<char>> mp; 
        for (auto& x : allowed){
           if(!mp.count({x[0], x[1]})) mp[{x[0], x[1]}] ={}; 
           mp[{x[0], x[1]}] .push_back( x[2]) ; 
        }
        string st =""; 
        return DFS(bottom, mp, 0,  st); 
    }
};

// ── Paste 2 at 17:24 ──
class Solution {
public:
    bool DFS(string& s,unordered_map<string, vector<char>>& mp, int i,  string& st){
        if (s.size()<=1) return true; 
        if (i == s.size()-1) {
            string tmp = st; 
            st = ""; 
           if ( DFS(tmp, mp, 0, st) ) return true;
           else {
              st= tmp; 
             return false; 
           }
        }
     
        if (!mp.count({s[i],s[i+1]})) return false; 
        for (auto c: mp[{s[i],s[i+1]}]){
            st.push_back(c); 
            if ( DFS(s, mp, i+1, st) ) return true;
            else 
                st.pop_back(); 
        }
            return false; 
    }
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        unordered_map <string, vector<char>> mp; 
        for (auto& x : allowed){
           if(!mp.count({x[0], x[1]})) mp[{x[0], x[1]}] ={}; 
           mp[{x[0], x[1]}] .push_back( x[2]) ; 
        }
        string st =""; 
        return DFS(bottom, mp, 0,  st); 
    }
};

// ── Paste 3 at 17:33 ──
class Solution {
public:
    unordered_map<string, bool> memo; 
    bool DFS(string& s,unordered_map<string, vector<char>>& mp, int i,  string& st){
        if (memo.count(s))  return memo[s];  
        if (s.size()<=1) {
            memo[s] = true;
            return true; 
        }
        if (i == s.size()-1) {
            string tmp = st; 
            st = ""; 
           if ( DFS(tmp, mp, 0, st) ) {
            memo[s] = true; 
            return true;
        }
           else {
              st= tmp; 
              memo[tmp] = false; 
             return false; 
           }
        }
     
        if (!mp.count({s[i],s[i+1]})) {
            memo[s] = false; 
            return false; }
        for (auto c: mp[{s[i],s[i+1]}]){
            st.push_back(c); 
            if ( DFS(s, mp, i+1, st) ) {
                memo[s] = true; 
                return true;
                }
            else 
                st.pop_back(); 
        }
      
            return false; 
    
}
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        unordered_map <string, vector<char>> mp; 
        for (auto& x : allowed){
           if(!mp.count({x[0], x[1]})) mp[{x[0], x[1]}] ={}; 
           mp[{x[0], x[1]}] .push_back( x[2]) ; 
        }
        string st =""; 
        return DFS(bottom, mp, 0,  st); 
    }
};
