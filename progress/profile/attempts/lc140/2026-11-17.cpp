// ── Paste 1 at 11:12 ──
class Solution {
public:
    unordered_map<int, string> mp; 
    void DFS(string& s, vector<string>& wordDict, int idx, string& tmp,  vector<string>& arr){
        // if (mp.count(idx)) {
        //     s+= mp[idx]; 
        //     arr.push_back(s); 
        //     return true; 
        // }
        if (idx == s.size()) {
            tmp.pop_back(); 
            arr.push_back(tmp); 
        }
        for(auto & x: wordDict){
            int l = x.size(); 
            if (idx+l <= s.size() && s.substr(idx, l)== x){
                string nx = x+ " "; 
                tmp+= nx ;
                DFS(s, wordDict, idx + l, tmp, arr);
                tmp.erase(tmp.size()-l); 
            }
        }


    }
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        vector<string> arr; 
        string tmp="";
        DFS(s, wordDict,0, tmp, arr);
        return arr; 
    }
};

// ── Paste 2 at 11:15 ──
class Solution {
public:
    unordered_map<int, string> mp; 
    void DFS(string& s, vector<string>& wordDict, int idx, string& tmp,  vector<string>& arr){
        // if (mp.count(idx)) {
        //     s+= mp[idx]; 
        //     arr.push_back(s); 
        //     return true; 
        // }
        if (idx == s.size()) {
          
            arr.push_back(tmp.substr(0, tmp.size()-1)); 
        }
        for(auto & x: wordDict){
            int l = x.size(); 
            if (idx+l <= s.size() && s.substr(idx, l)== x){
                string nx = x+ " "; 
                tmp+= nx ;
                DFS(s, wordDict, idx + l, tmp, arr);
                tmp.erase(tmp.size()-l-1); 
            }
        }


    }
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        vector<string> arr; 
        string tmp="";
        DFS(s, wordDict,0, tmp, arr);
        return arr; 
    }
};

// ── Paste 3 at 11:32 ──
class Solution {
public:
    unordered_map<int, vector<string> > mp; 
    vector<string> DFS(string& s, vector<string>& wordDict, int idx, vector<string>& arr){
        if (mp.count(idx)) {
            return mp[idx]; 
        }
        if (idx == s.size()) {
          return {""}; 
        }

        for(auto & x: wordDict){
            int l = x.size(); 
            if (idx+l <= s.size() && s.substr(idx, l)== x){
             if (!mp.count(idx)) mp[idx] ={}; 
                for (string& str: DFS(s, wordDict, idx + l, arr)){
                    string nx = str.empty()? x : x+ " "+ str; 
                    mp[idx].push_back(nx); 
                }
            }
        }
        return mp[idx]; 
    }
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        vector<string> arr; 
       return DFS(s, wordDict,0,  arr);

    }
};
