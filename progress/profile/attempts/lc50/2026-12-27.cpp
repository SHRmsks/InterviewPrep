// ── Paste 1 at 14:46 ──
class Solution {
public:
    double helper(double x, int n){
        if (n==0) return 1; 
        double t = helper(x, n/2);
        if (n%2==0) return t* t; 
        else return x*t*t;
   
    }
    double myPow(double x, int n) {
        long long N=n;
     if (N >=0)return helper(x, N);else return 1/(double)helper(x, -N); 
    }
};
