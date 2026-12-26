// ── Paste 1 at 10:30 ──
class Solution {
public:
unordered_map<string, bool> memo; 
    bool build(string& bottom, unordered_map<string, vector<char>>& mp, int i, string& tmp){
        if (memo.count(bottom)) return memo[bottom]; 
        if (bottom.size()== 1) {
            memo[bottom]= true; 
            return true; 
        }
        if (i== bottom.size()-1){
            string oTmp = tmp; 
            string obot = bottom; 

            bottom = oTmp; 
            tmp = ""; 
            if (build(bottom, mp, 0, tmp)) {
                memo[bottom] =true; 
                return true; 
            }
            else {
                memo[bottom] =false; 
                bottom = obot; 
                tmp = oTmp; 
                return false; 
            }
        }
        string curr = {bottom[i], bottom[i+1]}; 
        for (auto& x : mp[curr]){
            tmp.push_back(x); 
            if (build(bottom, mp, i+1, tmp)) {
                memo[bottom]= true; 
                return true; 
            }
            tmp.pop_back(); 
        }
        memo[bottom] =false; 
        return false; 
    }



    bool pyramidTransition(string bottom, vector<string>& allowed) {
        unordered_map<string, vector<char>>mp;
        for (auto& x: allowed){
            string m = {x[0],x[1]}; 
            mp[m].push_back(x[2]); 
        }
        string tmp=""; 
        return build(bottom, mp, 0,tmp ); 
    }
};

// ── Paste 2 at 10:38 ──
class Solution {
public:
unordered_map<string, bool> memo; 
    bool build(string& bottom, unordered_map<string, vector<char>>& mp, int i, string& tmp){
        if (memo.count(bottom)) return memo[bottom]; 
        if (bottom.size()== 1) {
            memo[bottom]= true; 
            return true; 
        }
        if (i>= bottom.size()){
            memo[bottom] = false; 
            return false; 
        }
        if (i== bottom.size()-1){
            string oTmp = tmp; 
            string obot = bottom; 

            bottom = oTmp; 
            tmp = ""; 
            if (build(bottom, mp, 0, tmp)) {
                memo[bottom] =true; 
                return true; 
            }
            else {
                memo[bottom] =false; 
                bottom = obot; 
                tmp = oTmp; 
                return false; 
            }
        }
        string curr = {bottom[i], bottom[i+1]}; 
        for (auto& x : mp[curr]){
            tmp.push_back(x); 
            if (build(bottom, mp, i+1, tmp)) {
                memo[bottom]= true; 
                return true; 
            }
            tmp.pop_back(); 
        }
        memo[bottom] =false; 
        return false; 
    }



    bool pyramidTransition(string bottom, vector<string>& allowed) {
        unordered_map<string, vector<char>>mp;
        for (auto& x: allowed){
            string m = {x[0],x[1]}; 
            mp[m].push_back(x[2]); 
        }
        string tmp=""; 
        return build(bottom, mp, 0,tmp ); 
    }
};
