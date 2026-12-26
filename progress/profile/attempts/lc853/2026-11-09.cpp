// ── Paste 1 at 10:51 ──
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> time (position.size(), {}); 
        for (int i =0; i< position.size(); i++ ) 
             time[i]={position[i],(target-position[i])/(double)speed[i]) ;
        sort(time.begin(), time.end(), [](auto& x, auto&y){return x.first > y.first}); 
        double cur =0;int fleets =0; 
        for (auto& [p,t]: cars) 
            if (t> cur) {fleets++; cur=t;}
    
        return fleets;
    }
};

// ── Paste 2 at 10:53 ──
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> time (position.size(), {0, 0.0}); 
        for (int i =0; i< position.size(); i++ ) 
             time[i]={position[i],(target-position[i])/(double)speed[i]} ;
        sort(time.begin(), time.end(), [](auto& x, auto&y){return x.first > y.first;}); 
        double cur =0;int fleets =0; 
        for (auto& [p,t]: time) 
            if (t> cur) {fleets++; cur=t;}
    
        return fleets;
    }
};
