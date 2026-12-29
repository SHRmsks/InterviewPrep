// ── Paste 1 at 16:28 ──
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        auto cmp=[](auto&x , auto&y){
            return x > y; 
        };
        priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
        for (int i = 0; i< nums.size(); i++){
            pq.push(nums[i]); 
            while(pq.size() > k) pq.pop();
        }
        return pq.top(); 
    }
};
