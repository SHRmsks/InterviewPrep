// ── Paste 1 at 10:44 ──
class Solution {
public:
    int hIndex(vector<int>& citations) {
        sort(citations.begin(), citations.end()); 
        
        for (int i =citations.size()-1 ;i >=0 ; i--){
            if (citations[i] < citations.size()-i) return citations.size()-i-1; 
        }
        return citations.size(); 
    }
};

// ── Paste 2 at 11:11 ──
class Solution {
public:
    bool  check(vector<int>& citations, int m ){
        int a =0; 
        for (int x: citations){
            if(x>=m)a++; 
        }
        return a>=m; 
    }
    int hIndex(vector<int>& citations) {
        int l=0 , r= citations.size();
        while (l<=r){
            int m=l+(r-l)/2; 
            if (check (citations, m)) l= m+1; 
            else r=m-1; 
        }
        return r; 

    }
};
