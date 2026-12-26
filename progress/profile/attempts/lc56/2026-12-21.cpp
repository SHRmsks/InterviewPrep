// ── Paste 1 at 20:24 ──
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
         vector<vector<int>> ans; 
         sort(intervals.begin(), intervals.end(), [](auto& x, auto& y){
return x[0]< y[0]; 
         });
         for (int i =0; i< intervals.size(); i++){
            if(ans.size() ==0) ans.push_back(intervals[i]); 
            else if (intervals[i][0] <= ans.back()[1]) ans.back()[1] = max(ans.back()[1], intervals[i][1]); 
            else ans.push_back(intervals[i]); 
         }
         return ans; 
    }
};
