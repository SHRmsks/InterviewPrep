// ── Paste 1 at 11:02 ──
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {


            int a= nums1.size(), b= nums2.size();

            int total = a+b; 

            int left = min(total/2, nums1.size()); 

            int l=0, r= left; 
            while (l<=r){
                int m = l+ (r-l)/2; 
                int right = total -m; 
                if (nums1[m-1] > nums2[right]) r=m-1; 
                else l=m+1; 
            }
            int n1l = (l-1 ==0? INT_MIN : nums1[l-2]);
            int n1r =  (l == nums1.size()? INT_MAX : nums1[l+1]);
            int right = total -l; 
            int n2l = (right-1 ==0? INT_MIN : nums2[right-2]);
             int n2r =  (right == nums2.size()? INT_MAX : nums2[right+1]);
             if(total%2 ==0) return (max(n1l, n2l)/(double)2+min(n1r+n2r)/(double)2 );
             else return n1r;
    }
};

// ── Paste 2 at 11:37 ──
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
if (nums1.size() > nums2.size())
            return findMedianSortedArrays(nums2, nums1);

            int a= nums1.size(), b= nums2.size();
            int total = a+b; 

            int left = min(total/2, (int)nums1.size()); 
            int l=0, r= left; 
            while (l<=r){
                int m = l+ (r-l)/2; 
                int right = total/2 -m; 

                if (m>0 && right < b&& nums1[m-1] > nums2[right]) r=m-1; 
                else l=m+1; 
            }
            int c1 =r ;
            int c2 = total/2 -c1; 
            int n1l = (c1 ==0? INT_MIN : nums1[c1-1]);
            int n1r =  (c1 == a ? INT_MAX : nums1[c1]);

            int n2l = (c2 ==0? INT_MIN : nums2[c2-1]);
             int n2r =  (c2 == b? INT_MAX : nums2[c2]);
             if(total%2 ==0) return (max(n1l, n2l)/(double)2+min(n1r , n2r)/(double)2 );
             else return min(n1r, n2r);
    }
};
