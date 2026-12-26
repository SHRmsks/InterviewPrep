// ── Paste 1 at 10:25 ──
class Solution {
public:
    double average(vector<int>& salary) {
        int mi = INT_MAX, ma =INT_MIN, sum=0; 
        for (auto x: salary){
            mi =min(mi , x); 
            ma = max(ma, x);
            sum += x;
        }
        return (sum -mi -ma) / (double) (salary.size()-2); 
        
    }
};
