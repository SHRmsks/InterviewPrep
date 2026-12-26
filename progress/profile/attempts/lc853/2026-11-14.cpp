// ── Paste 1 at 16:27 ──
```cpp
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> arr; 
        for (int i =0; i<position.size(); i++){
            arr.push_back({position[i], (target- position[i]) /(double)speed[i]}); 
        }
        sort(arr.begin(), arr.end(), [](auto& a, auto&b){return a.first > b.first;}); 
        double curMin = INT_MIN; int fleet =0; 

        for (int i =0; i< arr.size(); i++){
            cout << arr[i].first << " "<< arr[i].second << ", ";
           if (arr[i].second >  curMin) fleet++; 
           else curMin = arr[i].second; 
        }
        return fleet; 
    }
}; still forgot agian 
```

// ── Paste 2 at 16:28 ──
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int, double>> arr; 
        for (int i =0; i<position.size(); i++){
            arr.push_back({position[i], (target- position[i]) /(double)speed[i]}); 
        }
        sort(arr.begin(), arr.end(), [](auto& a, auto&b){return a.first > b.first;}); 
        double curMin = INT_MIN; int fleet =0; 

        for (int i =0; i< arr.size(); i++){
       
           if (arr[i].second >  curMin) {
            fleet++; 
            curMin = arr[i].second; 
           }
         
        }
        return fleet; 
    }
};
