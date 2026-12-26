// ── Paste 1 at 10:34 ──
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> arr;
        for (int i =0; i< position.size() ; i++){
            arr.push_back({position[i], (target-position[i])/(double)speed[i]}); 
        }
        sort(arr.begin(), arr.end(), [](auto& a, auto&b){return a.first > b.first; });
        double cur =0; int fleet =0; 
        for (int i =0; i< arr.size();i++){
          if(arr[i].second > cur) {
            fleet++; 
            cur = arr[i].second; 
          } 
          else cur = max(cur,arr[i].second);

        }
        return fleet; 
    }
};
