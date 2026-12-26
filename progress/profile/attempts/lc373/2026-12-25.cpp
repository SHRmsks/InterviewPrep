// ── Paste 1 at 10:09 ──
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<vector<int>> ans ; 
        auto cmp = [&](auto&x , auto& y){
            return nums1[x.first] + nums2[x.second]  > nums1[y.first]+ nums2[y.second] ;
        };
        priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp); 
        for (int i =0; i <nums1.size(); i++){
            pq.push({i, 0}); 
        }
        while (k> 0){
            auto [x, y]= pq.top(); 
            pq.pop(); 
            ans.push_back({nums1[x], nums2[y]});
            pq.push({x, y+1});  
            k--; 
        }
        return ans; 
    }
};

// ── Paste 2 at 10:10 ──
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<vector<int>> ans ; 
        auto cmp = [&](auto&x , auto& y){
            return nums1[x.first] + nums2[x.second]  > nums1[y.first]+ nums2[y.second] ;
        };
        priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp); 
        for (int i =0; i <nums1.size(); i++){
            pq.push({i, 0}); 
        }
        while (k> 0){
            auto [x, y]= pq.top(); 
            pq.pop(); 
            ans.push_back({nums1[x], nums2[y]});
            if(y+1 < nums2.size())
                pq.push({x, y+1});  
            k--; 
        }
        return ans; 
    }
};
