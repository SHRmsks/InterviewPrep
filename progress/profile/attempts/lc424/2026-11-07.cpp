// ── Paste 1 at 12:10 ──
class Solution {
public:
    int characterReplacement(string s, int k) {
        int l=0;
        char prev= '#'; 
        int best =1; 
        deque<int> used; 
        for (int r=0; r< s.size(); r++){
            if (prev == '#') prev = s[r]; 
            else if ( s[r]!=prev && k-- >0)  
                used .push_back(r); 
            else if (s[r]!= prev) {
                l = used.front()+1;
                used.pop_front();
            }
            if (l<=r)
                best =max(best, r-l+1); 
        }
        return best; 
    }
};
