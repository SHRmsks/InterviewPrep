// ── Paste 1 at 14:17 ──
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        vector<vector<string>> ans; 
        unordered_map<string, int> mp; 
        for (auto& x: strs){
            string tmp=x;
            sort(tmp.begin(), tmp.end()); 
            if (mp.count(tmp)) ans[mp[tmp]].push_back(x); 
            else {
                mp[tmp] = ans.size(); 
                ans.push_back({x}); 
            }
        }
        return ans;
    }
};
