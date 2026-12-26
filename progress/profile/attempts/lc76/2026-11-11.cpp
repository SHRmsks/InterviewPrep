// ── Paste 1 at 10:19 ──
class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> mp; 
        int m =t.size(), l=0, bestl=0, best=INT_MAX; 
        for (char x: t) 
            mp[x]++; 
        
        for (int r =0; r< s.size(); r++){
            if(mp.count(s[r])) 
                if(mp[s[r]]-- >0) m--; 

            while(m==0) {
              
                if(r-l+1 < best) {
                    best = r-l+1; 
                    bestl= l ; 
                }
                if (mp.count(s[l])) {
                    if (++mp[s[l++]]> 0) m++;
                } 
                else l++; 
            }
            

        }
        return best == INT_MAX? "" : s.substr(bestl, best) ; 
        
    }
};
