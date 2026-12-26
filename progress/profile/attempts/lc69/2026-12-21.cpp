// ── Paste 1 at 10:55 ──
class Solution {
public:
    int mySqrt(int x) {
        long long l=0, r= x; 
        while (l<=r){
            long long m =l+(r-l)/2; 
            if ((long long)m*m > (long long)x) r=m-1; 
            else l=m+1; 
        }
        return r; 
    }
};
