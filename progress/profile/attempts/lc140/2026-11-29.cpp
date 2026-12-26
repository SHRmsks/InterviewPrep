// ── Paste 1 at 13:16 ──
class Solution {
public:
    void DFS(string& s, vector<string>& wordDict, int i, string& tmp, vector<string>& ans){
        if (i == s.size()){
            tmp.pop_back(); 
            ans .push_back(tmp);
            return; 
        }
        for (string& x : wordDict){
            if (s.substr(i, x.size()) == x){
                tmp+= x; 
                tmp+= " ";
                DFS(s, wordDict, i+ x.size(), tmp, ans); 
                tmp.erase(tmp.size()-(x.size()+1)); 
            }
        }
        return ;
    }
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        vector<string> ans;
        string tmp= ""; 
        DFS(s, wordDict, 0, tmp, ans); 
        return ans; 
    }
};

// ── Paste 2 at 13:17 ──
class Solution {
public:
unordered_map<int, vector<string>> memo; 
    vector<string> DFS(string& s, vector<string>& wordDict, int i){
        if (memo.count(i)) return memo[i]; 
        if (i== s.size())  {
            memo[s.size()] = {""};
            return {""}; 
        }
        for (string& x : wordDict){
           
            if (i + x.size() <= s.size() && s.substr(i, x.size()) == x){
         
             for (string& m : DFS(s, wordDict, i+x.size())){
                string nx= m.empty()? x : x+ " "+ m;
                memo[i].push_back(nx); 
             }
            }
        }
        return memo[i]; 
    }

    vector<string> wordBreak(string s, vector<string>& wordDict) {
     
        return DFS(s, wordDict, 0); 
     
    }
};
