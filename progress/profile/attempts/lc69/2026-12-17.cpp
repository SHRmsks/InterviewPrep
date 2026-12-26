// ── Paste 1 at 11:05 ──
class Solution {
public:
    int mySqrt(int x) {
        long long  l=0, r= (long long )x+1;
        while(l < r){
        
            long long  m =l+(r-l)/2; 
           
            if (m*m > x) r=m;
            else l=m+1; 
        }
        return l-1;
    }
};

// ── Paste 2 at 11:05 ──
class Solution {
public:
    int mySqrt(int x) {
        int l=0, r= x+1;
        while(l < r){
        
            int m =l+(r-l)/2; 
           
            if (m*m > x) r=m;
            else l=m+1; 
        }
        return l;
    }
};

// ── Paste 3 at 11:05 ──
class Solution {
public:
    int mySqrt(int x) {
        int l=0, r= x;
        while(l + 1 < r){
        
            int m =l+(r-l)/2; 
           
            if (m*m >x) r=m-1; 
            else l=m; 
        }
        return ;
    }
};
