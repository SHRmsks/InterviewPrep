// ── Paste 1 at 11:00 ──
class Solution {
public:
    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        int p = 0; 
        for (int i =0; i< needs.size(); i++){
            p+= price[i]* needs[i]; 
        }

        for (auto& x: special){
            bool use = true; 
            for (int i =0; i< x.size()-1; i++){
                if (needs[i] < x[i])
                    use = false;
            }
            if (use){
                for (int i =0; i< x.size()-1; i++)
                    needs[i]-=x[i]; 
            int pUse =  x.back()+ shoppingOffers(price, special, needs); 
            if (p > pUse){
                for (int i =0; i< x.size()-1; i++)
                    needs[i]+=x[i]; 
                return p; 
            }else return pUse; 
        }
    }
    return p; 
    }
};

// ── Paste 2 at 11:06 ──
class Solution {
public:
map<vector<int>, int> mp; 
    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        if (mp.count(needs)) return mp[needs]; 
        int p = 0; 
        for (int i =0; i< needs.size(); i++){
            p+= price[i]* needs[i]; 
        }

        for (auto& x: special){
            bool use = true; 
            for (int i =0; i< x.size()-1; i++){
                if (needs[i] < x[i])
                    use = false;
            }
            if (use){
                for (int i =0; i< x.size()-1; i++)
                    needs[i]-=x[i]; 
            p = min(p, x.back()+ shoppingOffers(price, special, needs)); 
                for (int i =0; i< x.size()-1; i++)
                    needs[i]+=x[i]; 
             }
    }
    mp[needs] = p; 
    return p; 
    }
};
