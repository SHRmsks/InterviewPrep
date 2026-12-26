// ── Paste 1 at 10:48 ──
class Solution {
public:

    double DFS( unordered_map<string, vector<pair<string, double>>>& mp, string& a, string& b, unordered_set<string>& seen){
        if (a ==b) return 1.0;
        seen .insert(a); 
        for (auto& x: mp [a]){
            auto[s, v] = x; 
            if (seen.count(s)) continue; 
            double m = DFS(mp, s, b, seen); 
            if(m!= INT_MIN) return m* v; 
        }
        seen.erase(a); 
        
        return INT_MIN; 
    }
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
         vector<double> ans;
        unordered_map<string, vector<pair<string, double>>> mp; 
        for (int i =0;i <equations.size(); i++){
            string a = equations[i][0], b= equations[i][1];
            mp[a].push_back({b, values[i]}); 
            mp[b].push_back({a, 1/(double)values[i]}); 
        }

        for (int i= 0; i <queries.size(); i++){
            string a= queries[i][0], b= queries[i][1]; 
            unordered_set<string> seen; 
            if (mp.count(a)&& mp.count(b)){
                if (a==b) ans.push_back(1);
                else ans.push_back(DFS(mp, a, b, seen));
            }
            else ans.push_back(-1);
        }
        return ans; 
    }
};

// ── Paste 2 at 10:50 ──
class Solution {
public:

    double DFS( unordered_map<string, vector<pair<string, double>>>& mp, string& a, string& b, unordered_set<string>& seen){
        if (a ==b) return 1.0;
        seen .insert(a); 
        for (auto& x: mp [a]){
            auto[s, v] = x; 
            if (seen.count(s)) continue; 
            double m = DFS(mp, s, b, seen); 
            if(m!= -1.0) return m* v; 
        }
        
        return -1.0; 
    }
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
         vector<double> ans;
        unordered_map<string, vector<pair<string, double>>> mp; 
        for (int i =0;i <equations.size(); i++){
            string a = equations[i][0], b= equations[i][1];
            mp[a].push_back({b, values[i]}); 
            mp[b].push_back({a, 1/(double)values[i]}); 
        }

        for (int i= 0; i <queries.size(); i++){
            string a= queries[i][0], b= queries[i][1]; 
            unordered_set<string> seen; 
            if (mp.count(a)&& mp.count(b)){
                if (a==b) ans.push_back(1);
                else ans.push_back(DFS(mp, a, b, seen));
            }
            else ans.push_back(-1);
        }
        return ans; 
    }
};
