// ── Paste 1 at 10:30 ──
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<bool> seen(256, false);
        int l=0, best =0;
        for (int r=0; r< s.size(); r++){
            while(!seen[s[r]])
                seen[s[l++]] = true; 
            
            best = max(best, r-l+1); 
        }
        return best; 
    }
};

// ── Paste 2 at 10:32 ──
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<bool> seen(256, false);
        int l=0, best =0;
        for (int r=0; r< s.size(); r++){
            while(seen[s[r]])
                seen[s[l++]] = false; 
            seen[s[r]] =true; 
            best = max(best, r-l+1); 
        }
        return best; 
    }
};
