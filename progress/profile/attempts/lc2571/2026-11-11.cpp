// ── Paste 1 at 11:27 ──
class Solution {
public:
    int minOperations(int n) {
        if (n==0)return 0; 
        int l=0,  r= 20;
       while(l< r){
            int  m= l+(r-l)/2;
            if (pow(2,m) ==n) return 1;  
            if (pow(2,m) > n) r =m;
            else l=m+1; 
        }
        int diffl = n- pow(2, l-1);
        int diffr = pow(2,l)-n; 
        return 1 + min(minOperations(diffl),minOperations(diffr)) ; 
    }
};
