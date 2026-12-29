// ── Paste 1 at 11:08 ──
```cpp
class Solution {
public:

    double DFS( unordered_map<string, vector<pair<string, double>>>& mp, string&a, string&b, unordered_set<string>& st){
        if (a==b) return 1.0;
        st.insert(a); 
        for (auto& p : mp[a]){
            auto [s, v] = p;
            if(st.count(s)) continue;
            double ans  =DFS(mp, s, b, st);
            if (ans ==-1) return -1;
            else return v * ans; 
        }
        return -1; 
    }
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
         vector<double> ans;
        unordered_map<string, vector<pair<string, double>>> mp;
        for(int i =0; i< equations.size(); i++){
            string a = equations[i][0], b= equations[i][1]; 
            mp[a].push_back({b, values[i]});
            mp[b].push_back({a, 1/(double) values[i]});
        }
        for (auto& x: queries){
             string a = x[0], b=x[1]; 
            if (!mp.count(a) || !mp.count(b)) ans.push_back(-1); 
           else  if (a==b) ans.push_back(1);
           else {
            unordered_set<string> st;
            ans.push_back(DFS(mp, a, b, st)); 
            }
        }
        return ans;
    }
};
```

where is worng why i cannot do the the stiff i ddi before
