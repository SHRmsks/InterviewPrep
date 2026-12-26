// ── Paste 1 at 10:51 ──
class Solution {
public:
    string minWindow(string s, string t) {
      unordered_map<char, int> mp; 
      int missing =0; 
      for (char x: t){
        mp[x]++; 
        missing++; 
      } 
     
      int l =0, bestl =0, best = INT_MAX; 

      for (int r =0; r< s.size(); r++){
         if (mp.count(s[r])&& mp[s[r]]-- > 0)
            missing --; 

        while (missing == 0 && l<=r){
            if (best > r-l+1){
                best = r-l+1;
                 bestl = l;  
            }
           
            if (mp.count(s[l]) && ++mp[s[l++]] >0 ) missing++; 
            else l++; 
        }
      }
        return best == INT_MAX? "": s.substr(bestl, best); 
    }
};

// ── Paste 2 at 10:58 ──
    class Solution {
    public:
        string minWindow(string s, string t) {
        unordered_map<char, int> mp; 
        int missing =0; 
        for (char x: t){
            mp[x]++; 
            missing++; 
        } 
        
        int l =0, bestl =0, best = INT_MAX; 

        for (int r =0; r< s.size(); r++){
            if (mp.count(s[r])&& mp[s[r]]-- > 0)
                missing --; 

            while (missing == 0 && l<=r){
                if (best > r-l+1){
                    best = r-l+1;
                    bestl = l;  
                }
            
                if (mp.count(s[l]) && ++mp[s[l]] >0 ) missing++; 
                l++; 
            }
        }
            return best == INT_MAX? "": s.substr(bestl, best); 
        }
    };
