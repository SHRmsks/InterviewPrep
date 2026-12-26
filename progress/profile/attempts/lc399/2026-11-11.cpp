// ── Paste 1 at 17:18 ──
class Solution {
public:
    double find( unordered_map<string, vector<pair<string, double>> >& mp, unordered_set<string>& seen, string& start, string& end) {
        if (start == end) return 1.0; 
        if(seen.count(start)) return -1.0; 
        seen.insert(start); 
        for (auto& x: mp[start]) {
            auto [a,b] = x;  
            seen.insert(a); 
            double t = find(mp, seen, a, end); 
            if ( t != 1.0) return t* b; 
            else seen.erase(a); 
        }
        return -1.0; 
    }
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        vector<double> ans; 
        unordered_map<string, vector<pair<string, double>> > mp; 
        for (int i =0; i< equations.size(); i++) {
            string a = equations[i][0],  b = equations[i][1]; 
            if(!mp.count(a)) mp[a] = {}; 
            if(!mp.count(b)) mp[b] = {}; 
            mp[a].push_back({b, values[i]}); 
            mp[b].push_back({a, 1/ values[i]}); 
        }
        for (auto& x : queries) {
            unordered_set<string> seen;
            string a = x[0],  b = x[1]; 
            ans.push_back(find(mp, seen, a, b)); 
        }
        return ans; 
    }
};

// ── Paste 2 at 17:27 ──
class Solution {
public:
    double find( unordered_map<string, vector<pair<string, double>> >& mp, unordered_set<string>& seen, string& start, string& end) {
        if (start == end) return 1.0; 
        seen.insert(start); 
        for (auto& x: mp[start]) {
            auto [a,b] = x;  
            if(seen.count(a)) continue;  
            seen.insert(a); 
            double t = find(mp, seen, a, end); 
            if ( t != -1.0) return t* b; 
            else seen.erase(a); 
        }
        return -1.0; 
    }
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        vector<double> ans; 
        unordered_map<string, vector<pair<string, double>> > mp; 
        for (int i =0; i< equations.size(); i++) {
            string a = equations[i][0],  b = equations[i][1]; 
            if(!mp.count(a)) mp[a] = {}; 
            if(!mp.count(b)) mp[b] = {}; 
            mp[a].push_back({b, values[i]}); 
            mp[b].push_back({a, 1/ values[i]}); 
        }

      
        for (auto& x : queries) {
            unordered_set<string> seen;
            string a = x[0],  b = x[1]; 
            if (mp.count(a) && mp.count(b))
                ans.push_back(find(mp, seen, a, b)); 
            else ans.push_back(-1.0); 
        }
        return ans; 
    }
};
