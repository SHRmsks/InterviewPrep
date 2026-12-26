// ── Paste 1 at 10:21 ──
class Solution {
public:

   double DFS(unordered_map<string,vector<pair<string, double>>>& mp, string& a, string&b, unordered_set<string>&seen){
        if (a == b) return 1.0; 
        for (auto& x : mp[a]){
            auto [c, v] = x; 
            seen.insert(c); 
            double ans = DFS(mp, c, b, seen); 
            
            if (ans != (double)1e9){
                return ans*v; 
            }
            seen.erase(c); 
        }

        return (double)1e9; 
    }


    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        vector<double> ans; 
        unordered_map<string,vector<pair<string, double>>> mp; 
        for (int i =0; i< equations.size(); i++){
            mp[equations[i][0]].push_back({equations[i][1], values[i]}); 
             mp[equations[i][1]].push_back({equations[i][0], 1/values[i]}); 
        }

        for (auto& x: queries){
            string a = x[0], b= x[1]; 
            unordered_set<string> seen;
            if (!mp.count(a) || !mp.count(b)) ans.push_back(-1); 
            else if (a ==b) ans .push_back(1); 
            else {
                seen.insert(a); 
                double w = DFS(mp, a, b, seen);
                if (w != 1e9) ans.push_back(w); 
                else ans.push_back(-1);  
            }
        }
        return ans; 

    }
};

// ── Paste 2 at 10:21 ──
class Solution {
public:

   double DFS(unordered_map<string,vector<pair<string, double>>>& mp, string& a, string&b, unordered_set<string>&seen){
   
        if (a == b) return 1.0; 
        
        for (auto& x : mp[a]){
            auto [c, v] = x; 
            if (seen.count(c)) continue; 
            seen.insert(c); 
            double ans = DFS(mp, c, b, seen); 
            
            if (ans != (double)1e9){
                return ans*v; 
            }
            seen.erase(c); 
        }

        return (double)1e9; 
    }


    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        vector<double> ans; 
        unordered_map<string,vector<pair<string, double>>> mp; 
        for (int i =0; i< equations.size(); i++){
            mp[equations[i][0]].push_back({equations[i][1], values[i]}); 
             mp[equations[i][1]].push_back({equations[i][0], 1/values[i]}); 
        }

        for (auto& x: queries){
            string a = x[0], b= x[1]; 
            unordered_set<string> seen;
            if (!mp.count(a) || !mp.count(b)) ans.push_back(-1); 
            else if (a ==b) ans .push_back(1); 
            else {
                seen.insert(a); 
                double w = DFS(mp, a, b, seen);
                if (w != 1e9) ans.push_back(w); 
                else ans.push_back(-1);  
            }
        }
        return ans; 

    }
};
