// ── Paste 1 at 10:33 ──
class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> mp;
        int missing =0;
        for (auto& x: t){
            mp[x]++; 
            missing++; 
        }
       int  l =0, best =INT_MAX, bestl =0; 
       for (int r=0; r< s.size(); r++){
            if (mp.count(s[r]) && mp[s[r]]-->0) missing --; 
          
            while (missing ==0){
                if (r-l+1 < best) {
                 
                    best = r-l+1; 
                    bestl = l; 
                }
                if (mp.count(s[l]) &&  ++mp[s[l]]>0) missing++; 
                l++; 
            }   
       }
       return best == INT_MAX? "" : s.substr(bestl, best); 
    }
};
