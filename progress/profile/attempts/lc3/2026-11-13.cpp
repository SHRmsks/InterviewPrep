// ── Paste 1 at 10:48 ──
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> st; 
        int l =0, best=0; 
        for (int r=0; r< s.size(); r++){
            if (st.count(s[r])){
                while (l< r){
                    st.erase(s[l]); 
                   if(s[l] == s[r]){
                    l++; 
                    break;
                   } 
                    l++; 
                }
            }
            st.insert(s[r]);
            best = max(best, r-l+1);  
        }
        return best;

    }
};

// ── Paste 2 at 10:50 ──
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<bool> seen(256, false);
        int l =0, best=0; 
        for (int r=0; r< s.size(); r++){
            if (seen[s[r]]){
                while (l< r){
                   seen[s[l]] = false; 
                   if(s[l++] == s[r])
                    break;
                }
            }
           seen[s[r]] = true; 
            best = max(best, r-l+1);  
        }
        return best;

    }
};
