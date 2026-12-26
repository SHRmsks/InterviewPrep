// ── Paste 1 at 19:30 ──
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
      int l =0, r = nums.size()-1; 
      while (l<r){
        int x = nums[l] ;
        nums[l]= nums[r];
        nums[r]= x; 
        l++; 
        r--; 
      }

      
      l=0; r= k-1; 
      while (l<r){
        int x = nums[l] ;
        nums[l]= nums[r];
        nums[r]= x; 
        l++; 
        r--; 
      }
        l= k; r=nums.size()-1;
         while (l<r){
        int x = nums[l] ;
        nums[l]= nums[r];
        nums[r]= x; 
        l++; 
        r--; 
      }

    
    }
};

// ── Paste 2 at 19:31 ──
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        k%=nums.size();
      int l =0, r = nums.size()-1; 
      while (l<r){
        int x = nums[l] ;
        nums[l]= nums[r];
        nums[r]= x; 
        l++; 
        r--; 
      }

      
      l=0; r= k-1; 
      while (l<r){
        int x = nums[l] ;
        nums[l]= nums[r];
        nums[r]= x; 
        l++; 
        r--; 
      }
        l= k; r=nums.size()-1;
         while (l<r){
        int x = nums[l] ;
        nums[l]= nums[r];
        nums[r]= x; 
        l++; 
        r--; 
      }

    
    }
};
