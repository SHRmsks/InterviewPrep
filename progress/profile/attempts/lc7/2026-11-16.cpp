// ── Paste 1 at 10:03 ──
class Solution {
public:
    int reverse(int x) { 
         vector<int> arr(11, 0); 
         int i =0; 
         while (x!=0) {
            arr[i++] = x%10; 
            x /=10; 
        }

        int ans =0; 

       for (int k =0; k<i ;k++ ){
 
           if (ans >INT_MAX/10 || ans < INT_MIN/10 || (ans == INT_MAX/10 && arr[k] > INT_MAX%10 ) ||(ans == INT_MIN/10 && arr[k] < INT_MIN%10 )) return 0; 
           ans = ans*10 + arr[k]; 
        }
        return ans; 

    }
};
