// ── Paste 1 at 09:58 ──
class Solution {
public:
    string minWindow(string s, string t) {
       unordered_map<char, int> mp; 
       int m =0, l=0, best=INT_MAX, bestl=0; 
       for (char c: t) {
        mp[c]++; 
        m++; 
       } 
        for (int r =0; r< s.size(); r++){
            if (mp.count(s[r])) {
                if (mp[s[r]]-- >0) m --; 
                }
            while(m==0){
                if (r-l+1 <best) {
                    best =r-l+1;
                    bestl=l; 
                }
               if( mp.count(s[l]) && ++mp[s[l++]]>0) m++;
            }
        }
        return best == INT_MAX ? "" : s.substr(bestl, best); 
    }
};

// ── Paste 2 at 10:00 ──
class Solution {
public:
    string minWindow(string s, string t) {
       unordered_map<char, int> mp; 
       int m =0, l=0, best=INT_MAX, bestl=0; 
       for (char c: t) {
        mp[c]++; 
        m++; 
       } 
        for (int r =0; r< s.size(); r++){
            if (mp.count(s[r])) {
                if (mp[s[r]]-- >0) m --; 
                }
            while(m==0){
                if (r-l+1 <best) {
                    best =r-l+1;
                    bestl=l; 
                }
               if( mp.count(s[l]) && ++mp[s[l]]>0) {
                m++;
                l++;
                }
                l++; 
            }
        }
        return best == INT_MAX ? "" : s.substr(bestl, best); 
    }
};

// ── Paste 3 at 10:04 ──
class Solution {
public:
    string minWindow(string s, string t) {
       unordered_map<char, int> mp; 
       int m =0, l=0, best=INT_MAX, bestl=0; 
       for (char c: t) {
        mp[c]++; 
        m++; 
       } 
        for (int r =0; r< s.size(); r++){
            if (mp.count(s[r])) {
                if (mp[s[r]]-- >0) m --; 
                }
            while(m==0){
                if (r-l+1 <best) {
                    best =r-l+1;
                    bestl=l; 
                }
               if( mp.count(s[l])) {
          
                if ( ++mp[s[l++]]>0){
                        m++;   
                    }
              
                }
                else {
                l++; 
                }
            }
        }
        return best == INT_MAX ? "" : s.substr(bestl, best); 
    }
};
