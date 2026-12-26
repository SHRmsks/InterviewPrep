// ── Paste 1 at 10:04 ──
class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> mp; 
        int missing =0; 
        for (char x: t){
            mp[x]++;
            missing++; 
        }
        int l =0, bestl=0, best =1e9; 
        for (int i =0; i< s.size();i++){
            if(mp.count(s[i]) && mp[s[i]]-- > 0) missing --; 
            while(missing==0){
                if (i-l+1 <best){
                    best = i-l+1; 
                    bestl=l; 
                } 
                if(mp.count(s[l]) && ++ mp[s[l]] >0) missing++; 
                l++; 
            }
        }
        return best ==1e9? "":s.substr(bestl, best);  
    }
};
