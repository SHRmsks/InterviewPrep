// ── Paste 1 at 20:40 ──
class Solution {
public:
    long long findScore(vector<int>& nums) {
        bool done = true; 
        int minv = INT_MAX, mini = -1;  
        for (int i =0; i< nums.size(); i++) {
            if (nums[i] != -1 ) done = false;
          
            if (!done) {
                if (nums[i]< minv){
                    minv = nums[i]; 
                    mini = i; 
                }
             
            }
        }
        // for (auto x: nums) cout << x << " ";
        // cout<<endl; 
        if (done) return 0; 
        nums[mini] = -1; 
        if (mini>0) nums[mini-1] = -1;
        if (mini< nums.size()-1) nums[mini+1] =-1; 
        // cout << mini <<" "<<minv<<endl;
        return minv + findScore(nums); 
    }
};

// ── Paste 2 at 20:43 ──
it will TLE. Each call scans the whole array, and there are up to about n/2 calls, so it’s O(n²). With n = 1e5 that’s around 1e10 operations

// ── Paste 3 at 20:57 ──
class Solution {
public:
    long long findScore(vector<int>& nums) {
        vector<pair<int, int>> arr; 
        for (int i =0; i< nums.size(); i++) {
            arr.push_back({nums[i],i});
        }
        sort(arr.begin(), arr.end(), [](auto&x , auto&y){ return x.first< y.first; }); 
        vector<int> ava(nums.size(), false); 
        int i =0, ans = 0; 
        while (i< nums.size()){
            if (ava[arr[i].second]) {
                i++; 
                continue;
             }
           
            ans += arr[i].first; 
            ava[arr[i].second] =true; 
            if (arr[i].second>0)  ava[arr[i].second-1] =true; 
            if (arr[i].second< nums.size()-1)  ava[arr[i].second+1] =true;
            i++;
        }
        return ans; 
    }
};

// ── Paste 4 at 21:00 ──
class Solution {
public:
    long long findScore(vector<int>& nums) {
        vector<pair<int, int>> arr; 
        for (int i =0; i< nums.size(); i++) {
            arr.push_back({nums[i],i});
        }
        sort(arr.begin(), arr.end(), [](auto&x , auto&y){ 
        if(x.first == y.first) return x.second< y.second; 
        else return x.first< y.first; }); 
        vector<int> ava(nums.size(), false); 
        int i =0; long long ans = 0; 
        while (i< nums.size()){
            if (ava[arr[i].second]) {
                i++; 
                continue;
             }
           
            ans += arr[i].first; 
            ava[arr[i].second] =true; 
            if (arr[i].second>0)  ava[arr[i].second-1] =true; 
            if (arr[i].second< nums.size()-1)  ava[arr[i].second+1] =true;
            i++;
        }
        return ans; 
    }
};
