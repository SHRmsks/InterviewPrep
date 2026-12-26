// ── Paste 1 at 19:40 ──
class Solution {
public:
    map<vector<int>,int> mp; 
    int DFS(vector<int>& price, vector<vector<int>>& special, vector<int>& needs){
        if (mp.count(needs)) return mp[needs]; 
        int worst = 0; 
        for (int i =0; i < price.size(); i++) worst += needs[i]* price[i]; 

        for(int i =0; i < special.size(); i++){
            bool done = true;

           for(int j =0; j< special[i].size()-1; j++ ){
            if (needs[j] < special[i][j]) {
                done = false; 
                break;
             }
           }
           if (done) {
                for(int j =0; j< special[i].size()-1; j++){
                    needs[j]-= special[i][j]; 
                }
                worst = min(worst, DFS(price, special, needs)+ special[i].back()); 

                for(int j =0; j< special[i].size()-1; j++){
                    needs[j]+= special[i][j]; 
                }
            }
            }
            mp[needs] = worst; 
            return worst; 
    }
    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        
return DFS(price, special, needs); 
    }
};
