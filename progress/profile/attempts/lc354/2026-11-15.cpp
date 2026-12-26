// ── Paste 1 at 14:27 ──
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(), envelopes.end(), [](auto&x , auto&y){
            if (x[0] == y[0]) return x[1] > y[1]; 
            return x[0]< y[0]; 
        });
        int best =1, prev=0;

        for (int r= 1; r< envelopes.size(); r++){
            if (envelopes[r][0] > envelopes[prev][0] &&  envelopes[r][1] > envelopes[prev][1]) {
                prev = r; 
                best ++; 
            }
        }
        return best; 
    }
};

// ── Paste 2 at 15:10 ──
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(), envelopes.end(), [](auto&x , auto&y){
            if (x[0] == y[0]) return x[1] > y[1]; 
            return x[0]< y[0]; 
        });
        vector<int> tails ; 

        for(auto& e: envelopes){
            int h = e[1]; 
            int l=0, r = tails.size(); 
            while (l< r){
                int m =l+(r-l)/2; 
                if(tails[m] >= h) r= m; 
                else l=m+1; 
            }
            if (l == tails.size()) tails.push_back(h); 
            else tails[l] =h ;
        }
        return tails.size(); 
    }
};
