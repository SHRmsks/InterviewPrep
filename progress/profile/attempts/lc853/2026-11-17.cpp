// ── Paste 1 at 10:17 ──
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> arr; 
        for (int i =0; i< position.size(); i++){
            arr.push_back({position[i], (target-position[i])/(double)speed[i]}); 
        }
        sort(arr.begin(), arr.end(),[](auto&x , auto& y){
            return x.first > y.first ;
        });
        int fleet=0; double curr = 0; 
        for (auto& x : arr){
            if (x.second > curr) {
                fleet++;
                curr = x.second;
            }
            else curr = min(curr, x.second); 
        }
        return fleet; 
    }
};

// ── Paste 2 at 10:19 ──
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> arr; 
        for (int i =0; i< position.size(); i++){
            arr.push_back({position[i], (target-position[i])/(double)speed[i]}); 
        }
        sort(arr.begin(), arr.end(),[](auto&x , auto& y){
            return x.first > y.first ;
        });
        for (auto& x : arr){
            cout << x.first << " "<< x.second << ", ";
        }
        int fleet=0; double curr = 0; 
        for (auto& x : arr){
            if (x.second > curr) {
                fleet++;
                curr = x.second;
            }
            else curr = max(curr, x.second); 
        }
        return fleet; 
    }
};

// ── Paste 3 at 10:20 ──
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> arr; 
        for (int i =0; i< position.size(); i++){
            arr.push_back({position[i], (target-position[i])/(double)speed[i]}); 
        }
        sort(arr.begin(), arr.end(),[](auto&x , auto& y){
            return x.first > y.first ;
        });
    
        int fleet=0; double curr = 0; 
        for (auto& x : arr){
            if (x.second > curr) {
                fleet++;
                curr = x.second;
            }
          
        }
        return fleet; 
    }
};
