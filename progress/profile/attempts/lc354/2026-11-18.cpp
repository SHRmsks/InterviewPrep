// ── Paste 1 at 10:34 ──
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(), envelopes.end(),[](auto& x, auto& y){
            if (x[0]== y[0]) return x[1] > y[1]; 
            return x[0] < y[0];
        });

        vector<int> tails; 
        for (int i =0; i< envelopes.size(); i++){
            int h = envelopes[i][1]; 
            int l =0, r= tails.size(); 
            while (l< r){
                int m = l+(r-l)/2; 
                if (tails[m] >= h) r= m; 
                else l++; 
            }
            if (l== tails.size()) tails.push_back(h); 
            else tails[l] =h; 
        }
        return tails.size(); 
    }
};

// ── Paste 2 at 10:34 ──
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(), envelopes.end(),[](auto& x, auto& y){
            if (x[0]== y[0]) return x[1] > y[1]; 
            return x[0] < y[0];
        });

        vector<int> tails; 
        for (int i =0; i< envelopes.size(); i++){
            int h = envelopes[i][1]; 
            int l =0, r= tails.size(); 
            while (l< r){
                int m = l+(r-l)/2; 
                if (tails[m] >= h) r= m; 
                else l =m+1; 
            }
            if (l== tails.size()) tails.push_back(h); 
            else tails[l] =h; 
        }
        return tails.size(); 
    }
};
