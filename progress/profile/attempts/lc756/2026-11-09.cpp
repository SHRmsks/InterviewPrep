// ── Paste 1 at 09:47 ──
class Solution {
public:
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        if (bottom.size() <2) return false; 
        unordered_map<string, char> mp;
        for (string x: allowed) {
            mp[{x[0], x[1]}] = x[2]; 
        }
        while (bottom != "" ){
           
        string nextlvl;
            for (int i =0; i< bottom.size()-1; i++){
                string tmp = {bottom[i],bottom[i+1]};
                
                if (mp.count(tmp)) nextlvl.push_back(mp[tmp]);
                else return false; 
            }
            if (nextlvl.size() ==1 ) return true; 
            bottom = nextlvl; 
        }
        return false; 
    }
};

// ── Paste 2 at 10:15 ──
class Solution {
public:
    bool DFS(string& bottom, unordered_map<string, vector<char>>& mp, int i, string& tmp){
            if (bottom.size() ==1 ) return true; 
            if(i >= bottom.size()-1) {
                string newt = tmp;
                tmp = "";  
                if (!DFS(newt, mp, 0, tmp)) {
                    tmp = newt; 
                    return false; 
                }else return true; 
            }
            string t = {bottom[0],bottom[1]}; 
            if (mp.count(t)){ 
                for(char x: mp[t]){
                    tmp.push_back(x); 
                    if (!DFS(bottom, mp, i+1, tmp)) tmp.pop_back(); 
                    else return true; 
                }
            }
        return false; 
    }
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        if (bottom.size() <2) return false; 
        unordered_map<string, vector<char>> mp;
        for (string x: allowed) {
            if (!mp.count({x[0],x[1]}))  mp[{x[0], x[1]}] ={}; 
            mp[{x[0], x[1]}].push_back (x[2]) ; 
        }
        string tmp =""; 
        return DFS(bottom, mp, 0, tmp);
       
    }
};

// ── Paste 3 at 10:16 ──
class Solution {
public:
    bool DFS(string& bottom, unordered_map<string, vector<char>>& mp, int i, string& tmp){
            if (bottom.size() ==1 ) return true; 
            if(i >= bottom.size()-1) {
                string newt = tmp;
                tmp = "";  
                if (!DFS(newt, mp, 0, tmp)) {
                    tmp = newt; 
                    return false; 
                }else return true; 
            }
            string t = {bottom[i],bottom[i+1]}; 
            if (mp.count(t)){ 
                for(char x: mp[t]){
                    tmp.push_back(x); 
                    if (!DFS(bottom, mp, i+1, tmp)) tmp.pop_back(); 
                    else return true; 
                }
            }
        return false; 
    }
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        if (bottom.size() <2) return false; 
        unordered_map<string, vector<char>> mp;
        for (string x: allowed) {
            if (!mp.count({x[0],x[1]}))  mp[{x[0], x[1]}] ={}; 
            mp[{x[0], x[1]}].push_back (x[2]) ; 
        }
        string tmp =""; 
        return DFS(bottom, mp, 0, tmp);
       
    }
};

// ── Paste 4 at 10:20 ──
class Solution {
public:
    unordered_map<string, bool> memo; 
    bool DFS(string& bottom, unordered_map<string, vector<char>>& mp, int i, string& tmp){
            if (memo.count(bottom)) return memo[bottom]; 
            if (bottom.size() ==1 ) {
                memo[bottom] = true;
                return true; 
            }
            if(i >= bottom.size()-1) {
                string newt = tmp;
                tmp = "";  
                if (!DFS(newt, mp, 0, tmp)) {
                    tmp = newt; 
                    memo[newt] = false; 
                    return false; 
                }else {
                     memo[newt] = true;  
                    return true; 
                    }
            }
            string t = {bottom[i],bottom[i+1]}; 
            if (mp.count(t)){ 
                for(char x: mp[t]){
                    tmp.push_back(x); 
                    if (!DFS(bottom, mp, i+1, tmp)) tmp.pop_back(); 
                    
                    else   { 
                        memo[bottom] = true; 
                        return true; 
                    
                    }
                }
            }
        return false; 
    }
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        if (bottom.size() <2) return false; 
        unordered_map<string, vector<char>> mp;
        for (string x: allowed) {
            if (!mp.count({x[0],x[1]}))  mp[{x[0], x[1]}] ={}; 
            mp[{x[0], x[1]}].push_back (x[2]) ; 
        }
        string tmp =""; 
        return DFS(bottom, mp, 0, tmp);
       
    }
};
