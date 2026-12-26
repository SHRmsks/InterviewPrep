// ── Paste 1 at 10:31 ──
class Solution {
public:
    int candy(vector<int>& ratings) {
        vector<int> a (ratings.size(), 1);
        for(int i =0; i < ratings.size()-1; i++){
            if(ratings[i]> ratings[i+1]){
                a[i] = a[i+1]+1; 
            }
        }
        for (int i=ratings.size()-1; i>0; i--){
            if(ratings[i]> ratings[i-1]){
                a[i]= max(a[i], a[i-1]+1);
            }
        }
        
        int ans =0; 
        for (int x: a){
            ans += x; 
         
        }
        return ans; 
    }
};

// ── Paste 2 at 10:35 ──
class Solution {
public:
    int candy(vector<int>& ratings) {
        vector<int> a (ratings.size(), 1);
        for(int i =1; i < ratings.size(); i++){
            if(ratings[i]> ratings[i-1]){
                a[i] = a[i-1]+1; 
            }
        }
        for (int i=ratings.size()-2; i>=0; i--){
            if(ratings[i]> ratings[i+1]){
                a[i]= max(a[i], a[i+1]+1);
            }
        }
        
        int ans =0; 
        for (int x: a){
       
            ans += x; 
         
        }
        return ans; 
    }
};
