// ── Paste 1 at 10:09 ──
class Solution {
public:
    int maxArea(vector<int>& height) {
        int l=0, r = height.size()-1, best =0; 
        while(l <r){
            if (height[l] > height[r]) {
                best = max (best, height[r] * r-l) ; 
                r++; 
            }else {
                 best = max (best, height[l] * r-l) ; 
                 l++;
            }
        }
        return best; 
    }
};

// ── Paste 2 at 10:10 ──
class Solution {
public:
    int maxArea(vector<int>& height) {
        int l=0, r = height.size()-1, best =0; 
        while(l <r){
            if (height[l] > height[r]) {
                best = max (best, height[r] * r-l) ; 
                r--; 
            }else {
                 best = max (best, height[l] * r-l) ; 
                 l++;
            }
        }
        return best; 
    }
};

// ── Paste 3 at 10:16 ──
class Solution {
public:
    int maxArea(vector<int>& height) {
        int l=0, r = height.size()-1, best =0; 
        while(l <r){
          
            if (height[l] > height[r]) {
              
                best = max (best, height[r] * (r-l)) ; 
              
                r--; 
            }else {
                best = max (best, height[l] * (r-l))  ; 
              
                l++;
            }
        }
        return best; 
    }
};
