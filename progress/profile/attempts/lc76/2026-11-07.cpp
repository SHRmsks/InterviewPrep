// ── Paste 1 at 10:29 ──
class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> mp; 
        int missing =0, l=0,  best= INT_MAX, bestl=0; 
        for (auto c: t) {
            mp[c]++; 
            missing++; 
        }
        
        for (int r =0; r < s.size(); r++){
            if(mp.count(s[r])){
               if(s[r]-- >0)
                missing--; 
            }
            while(missing ==0) {
                if (r-l+1 < best) {
                    bestl=l; 
                    best = r-l+1; 
                }
                if (mp.count(s[l] && ++mp[s[l++]] >0 )) {
                    missing++;
                    break; 
                }
                else l++; 
            }

        }
        return best == INT_MAX? "" : s.substr(bestl, best); 
    }
};

// ── Paste 2 at 10:42 ──
class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> mp; 
        int missing =0, l=0,  best= INT_MAX, bestl=0; 
        for (auto c: t) {
            mp[c]++; 
            missing++; 
        }

        for (int r =0; r < s.size(); r++){
            if(mp.count(s[r])){
               if(s[r]-- >0)
                missing--; 
            }
          
            while(l< r && missing ==0) {
              
                if (r-l+1 < best) {
                    bestl=l; 
                    best = r-l+1; 
                }
                // cout << bestl << " " << best<< endl; 
                if (mp.count(s[l])) {
                    mp[s[l]]++; 
                    if (mp[s[l]] >0) {
                        cout << l<<endl;
                        missing++;
                        l++; 
                         break; 
                    }
                }
                l++; 
            }

        }
        return best == INT_MAX? "" : s.substr(bestl, best); 
    }
};
