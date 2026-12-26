// ── Paste 1 at 10:40 ──
class Solution {
public:
    long long findScore(vector<int>& nums) {
        vector<pair<int, int>> v; 
        unordered_map<int, int> mp; 
        for (int i =0; i< nums.size(); i++){
            v.push_back({nums[i],i}); 
            mp.insert({i, nums[i]}); 
        }
        sort(v.begin(), v.end(), [](auto&x, auto&y){
            return x.first < y.first; 
        }); 
        int i=0, ans =0; 

        while(i<nums.size() && !mp.empty()){
            auto [val, idx] = v[i++]; 
            if (!mp.count(idx)) continue; 
            ans += val; 
            if (idx+1 < nums.size() && mp.count(idx+1)) mp.erase(idx+1); 
            if (idx-1>=0 && mp.count(idx-1)) mp.erase(idx-1); 
            
        }
        return ans; 
    }
};

// ── Paste 2 at 10:41 ──
class Solution {
public:
    long long findScore(vector<int>& nums) {
        vector<pair<int, int>> v; 
        unordered_map<int, int> mp; 
        for (int i =0; i< nums.size(); i++){
            v.push_back({nums[i],i}); 
            mp.insert({i, nums[i]}); 
        }
        sort(v.begin(), v.end(), [](auto&x, auto&y){
            if (x.first == y.first) return x.second < y.second; 
            return x.first < y.first; 
        }); 
        int i=0; long long  ans =0; 

        while(i<nums.size() && !mp.empty()){
            auto [val, idx] = v[i++]; 
            if (!mp.count(idx)) continue; 
            ans += val; 
            if (idx+1 < nums.size() && mp.count(idx+1)) mp.erase(idx+1); 
            if (idx-1>=0 && mp.count(idx-1)) mp.erase(idx-1); 
            
        }
        return ans; 
    }
};
