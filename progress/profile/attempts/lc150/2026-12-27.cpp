// ── Paste 1 at 17:18 ──
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        deque<int> st; 
        for (string& x: tokens){
            if (x == "+" || x== "-" || x=="/" || x== "*"){
                int last = st.back();
                st.pop_back(); 
                int last2 = st.back();
                st.pop_back();
                if (x =="+")
                    st.push_back(last+last2); 
                else if (x=="-")
                    st.push_back(last2-last); 
                else if (x=="*")
                    st.push_back(last*last2); 
                else {
                   
                     st.push_back(last2/last); 
                }

                   
            }
            else {
                int m =0; 
                for (int i =0; i< x.size();i++){
                    m = m*10+ x[i] -'0'; 
                }
                st.push_back(m); 
            }
            // cout << st.back()<< " "; 
          
        }
          return st.back();
    }
};

// ── Paste 2 at 17:22 ──
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        deque<int> st; 
        for (string& x: tokens){
            if (x == "+" || x== "-" || x=="/" || x== "*"){
                int last = st.back();
                st.pop_back(); 
                int last2 = st.back();
                st.pop_back();
                if (x =="+")
                    st.push_back(last+last2); 
                else if (x=="-")
                    st.push_back(last2-last); 
                else if (x=="*")
                    st.push_back(last*last2); 
                else {
                   
                     st.push_back(last2/last); 
                }

                   
            }
            else {
                int m =0; 
                bool neg =false; 
                for (int i =0; i< x.size();i++){
                   if (x[i]== '-') {
                     neg =true;
                     continue; 
                    }
                    m= m*10 + x[i]-'0'; 
                }
                if (neg) m =-m; 
                st.push_back(m); 
            }
          
          
        }
          return st.back();
    }
};
