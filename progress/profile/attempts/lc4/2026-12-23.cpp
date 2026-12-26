// ── Paste 1 at 10:19 ──
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if(nums1.size() < nums2.size()) return findMedianSortedArrays(nums2, nums1); 
        int a = nums1.size(), b = nums2.size(); 
        int half  = (a+b+1)/2; 
        int l = 0, r= min(a, half); 
        while (l<=r){
            int m = l+(r-l)/2;
            int n = half -m;

            if (m>0 && n<b && nums1[m-1]> nums2[n]) r=m-1; 
            else l=  m+1; 
        }

        int n = half -r; 
        int n1l = r>0 ? nums1[r-1] : INT_MIN; 
        int n1r = r<a? nums1[r] : INT_MAX; 
        int n2l = n > 0 ? nums2[n-1]: INT_MIN; 
        int n2r = n < b ? nums2[n]: INT_MAX; 
        if ((a+b) %2 ==0) return max(n1l, n2l) / (double)2 + min(n1r, n2r) /(double)2; 
        else return max(n1l, n2l); 
    }
};
