// ── Paste 1 at 10:25 ──
class Solution {
public:
    string simplifyPath(string path) {
        deque<string> st; 
        stringstream ss(path); 
        string token; 
        while (getline(ss, token, '/')){
            if (token ==".." && !st.empty() ) st.pop_back(); 
            else if (token!= "." && token !="" && token !="..") st.push_back(token); 
        }
        string b =""; 
        
       while(!st.empty()){
            b+= st.front(); 
            st.pop_front();
            b+='/'; 
        }
        if(b.size()> 0) b.pop_back(); 
        string ans = '/' + b; 
        return ans; 
    }
};
