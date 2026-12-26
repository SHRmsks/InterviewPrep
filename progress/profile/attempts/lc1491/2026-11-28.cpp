// ── Paste 1 at 10:44 ──
class Solution {
public:
    double average(vector<int>& salary) {
        int mi =INT_MAX, ma = INT_MIN, sum =0; 
        for (int i=0; i< salary.size(); i++){
            sum += salary[i];
            mi = min(mi, salary[i]);
             ma = max(ma, salary[i]);
        }
        return (sum-mi-ma)/ (double) (salary.size()-2); 
    }
};
