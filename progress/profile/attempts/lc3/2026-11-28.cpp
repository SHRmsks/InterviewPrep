// ── Paste 1 at 22:06 ──
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char>st;
        int l =0, ans =0; 
        for (int r=0; r< s.size(); r++){
          
            while (st.count(s[r])){
                if (st.count(s[l])) st.erase(s[l]) ; 
                l++; 
            }
            st.insert(s[r]); 
            ans = max(ans, r-l+1); 
        }
        return ans; 
    }
};

// ── Paste 2 at 22:10 ──
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<bool> st(256, false); 
        int l =0, ans =0; 
        for (int r=0; r< s.size(); r++){
            while (st[s[r]]){
                if (st[s[l]]) st[s[l]] =false ; 
                l++; 
            }
            st[s[r]] = true; 
            ans = max(ans, r-l+1); 
        }
        return ans; 
    }
};
