// ── Paste 1 at 11:58 ──
class Solution {
public:
    bool diff(string& m, string& x){
        int s =1;
        for (int i=0; i< m.size(); i++){
            if(m[i]!= x[i]){
                if (s ==0) return false;
                else s--;
            }
        }
        return true; 
    }
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        unordered_set<string> st(bank.begin(), bank.end()); 
        unordered_set<string> seen;
        deque<pair<string,int>> q;
        q.push_back ({startGene,0}); 

        while (!q.empty()){
            auto [x,v] = q.front();
            q.pop_front(); 
            if(x== endGene) return v; 
            seen.insert(x);
            for(auto m: st){
                
                if (diff(m, x) && !seen.count(m)) {
                   
                    q.push_back({m, v+1}); 
                }
            }
        }
    return -1; 
    }
};
