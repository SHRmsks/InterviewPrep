// ── Paste 1 at 11:32 ──
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size()< nums2.size()) return findMedianSortedArrays(nums2, nums1); 
        int a = nums1.size(), b =nums2.size(); 
        int half = (a+b)/2; 
        int l =0, r = min(half, a); 
        // []
        while(l<=r){
            int m = l+ (r-l)/2; 
            int n = half -m ;
            if (m>0 && n < nums2.size() && nums1[m-1] > nums2[n]) r= m-1; 
            else l=m+1; 
        }
        int n2s = half -r; 
        int n1l = r-2>=0? nums1[r-2]: INT_MIN;
        int n1r = r-1 >=0 ? nums1[r-1] : INT_MIN; 
        int n2l = n2s-2 >=0? nums2[n2s -2]: INT_MIN; 
        int n2r = n2s-1 >0 ? nums2[n2s-1] : INT_MIN; 
        if ((a+b)%2 == 0) return max(n1l,n2l)/(double)2 + min(n1r, n2r)/(double)2; 
        else return max(n1r, n2r); 
      
    }
};

// ── Paste 2 at 11:53 ──
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size()< nums2.size()) return findMedianSortedArrays(nums2, nums1); 
        int a = nums1.size(), b =nums2.size(); 
        int half = (a+b)/2; 
        int l =0, r = min(half, a); 
        // []
        while(l<=r){
            int m = l+ (r-l)/2; 
            int n = half -m ;
            if (m>0 && n < nums2.size() && nums1[m-1] > nums2[n]) r= m-1; 
            else l=m+1; 
        }
        int n2s = half -r; 
        int n1l = r>0? nums1[r-1]: INT_MIN;
        int n1r = r <a ? nums1[r] : INT_MAX; 
        int n2l = n2s  >0? nums2[n2s -1]: INT_MIN; 
        int n2r = n2s <b ? nums2[n2s] : INT_MAX; 
        if ((a+b)%2 == 0) return max(n1l,n2l)/(double)2 + min(n1r, n2r)/(double)2; 
        else return min(n1r, n2r); 
      
    }
};
