// ── Paste 1 at 10:49 ──
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_map<int, int> mp;
        int best =0; 
        for (int x: nums){
            if (mp.count(x)) continue;
            mp[x] = (mp.count(x-1) ? mp[x-1] : 0)  +( mp.count(x+ 1) ? mp[x+1] : 0) + 1;
            if (mp.count(x-1)) mp[x-mp[x-1]] =mp[x];
            if (mp.count(x+1)) mp[x+mp[x+1]] =mp[x];
            best = max(best, mp[x]); 
        }
        return best; 

    }
};
