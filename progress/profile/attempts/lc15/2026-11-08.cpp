// ── Paste 1 at 10:53 ──
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end()); 
        vector<vector<int>> ans; 
        for (int i =0; i< nums.size()-2; i++){
            if(i>0&& nums[i-1] ==nums[i]) continue; 
            int l=i+1, r= nums.size()-1, d = -nums[i];
            while(l<r){
                if (nums[l]+ nums[r]==d) {
                    ans.push_back({nums[i], nums[l], nums[r]}); 
                    l++; r--; 
                }
                if (nums[l]+ nums[r] > d) r--; 
                else l++; 

                while (l>0 && nums[l-1] ==nums[l]) l++; 
                while (r<nums.size()-1 && nums[r+1] ==nums[r]) r--;  
            }
        }
        return ans; 
    }
};

// ── Paste 2 at 11:04 ──
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end()); 
        vector<vector<int>> ans; 
        for (int i =0; i< nums.size()-2; i++){
            if(i>0&& nums[i-1] ==nums[i]) continue; 
            cout << i << endl;
            int l=i+1, r= nums.size()-1, d = -nums[i];
            while(l<r){
             
                if (nums[l]+ nums[r]==d) {
                    ans.push_back({nums[i], nums[l], nums[r]}); 
                    l++; 
                    r--; 
                    
                   
                }
                else if (nums[l]+ nums[r] > d) r--; 
                else l++; 
                while (l>0&& nums[l-1] ==nums[l]) l++; 
                while ( r< nums.size()-1 && nums[r+1] ==nums[r]) r--; 
            }
        }
        return ans; 
    }
};

// ── Paste 3 at 11:06 ──
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end()); 
        vector<vector<int>> ans; 
        for (int i =0; i< nums.size()-2; i++){
            if(i>0&& nums[i-1] ==nums[i]) continue; 
            int l=i+1, r= nums.size()-1, d = -nums[i];
            while(l<r){
             
                if (nums[l]+ nums[r]==d) {
                    ans.push_back({nums[i], nums[l], nums[r]}); 
                    l++; 
                    r--; 
                    while (l< r && l>0&& nums[l-1] ==nums[l]) l++; 
                    while ( l< r&& r< nums.size()-1 && nums[r+1] ==nums[r]) r--; 
                   
                }
                else if (nums[l]+ nums[r] > d) r--; 
                else l++; 
                
            }
        }
        return ans; 
    }
};
