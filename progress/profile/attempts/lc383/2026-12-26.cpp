// ── Paste 1 at 11:16 ──
class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        unordered_map<char, int> mp; 
        for (char x: magazine) mp[x]++; 
        for (char x: ransomNote){
            if(!mp.count(x)) return false;
            if (mp[x] <=0) return false; 
            mp[x]--; 
        }
        return true; 
    }
};
