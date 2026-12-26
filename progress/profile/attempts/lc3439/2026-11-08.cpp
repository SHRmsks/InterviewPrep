// ── Paste 1 at 12:40 ──
class Solution {
public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime, vector<int>& endTime) {
        vector<int> tmp; 
        if (startTime.size()>0  ) tmp.push_back(startTime[0]-0) ; 
        for (int i =1; i< startTime.size(); i++){
            tmp.push_back(startTime[i]- endTime[i-1]);
        }
         if (endTime.size()>0 ) tmp.push_back(eventTime - endTime.back()) ;
         int val=0, best =0; 
        for (int l =0; l< tmp.size()- (k+1); l++){
            if(l==0){
                for(int r=0; r< k+1; r++){
                    val += tmp[r]; 
                    best = max(best, val); 
                } 
            }
            else {
                val = val - tmp[l-1] + tmp[l+(k+1)];
                best = max(best, val); 
            }
        }
        return best; 
        

    }
};

// ── Paste 2 at 12:45 ──
class Solution {
public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime, vector<int>& endTime) {
        vector<int> tmp; 
        if (startTime.size()>0  ) tmp.push_back(startTime[0]-0) ; 
        for (int i =1; i< startTime.size(); i++){
            tmp.push_back(startTime[i]- endTime[i-1]);
        }
         if (endTime.size()>0 ) tmp.push_back(eventTime - endTime.back()) ;
         int val=0, best =0; 
       
        for (int l =0; l< tmp.size()- (k+1); l++){
            if(l==0){
                for(int r=0; r< k+1; r++){
                    val += tmp[r]; 
                } 
              best = max(best, val); 
            }
            else {
               
                val = val - tmp[l-1] + tmp[l+k];
               
                best = max(best, val); 
            }
        }
        return best; 
        

    }
};

// ── Paste 3 at 12:49 ──
class Solution {
public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime, vector<int>& endTime) {
        vector<int> tmp; 
        if (startTime.size()>0  ) tmp.push_back(startTime[0]-0) ; 
        for (int i =1; i< startTime.size(); i++){
            tmp.push_back(startTime[i]- endTime[i-1]);
        }
         if (endTime.size()>0 ) tmp.push_back(eventTime - endTime.back()) ;
         int val=0, best =0; 
         for(auto x: tmp) cout<< x<< " ";
        for (int l =0; l< tmp.size()- k; l++){
            if(l==0){
                for(int r=0; r< k+1; r++){
                    val += tmp[r]; 
                } 
              best = max(best, val); 
            }
            else {
               
                val = val - tmp[l-1] + tmp[l+k];
               
                best = max(best, val); 
            }
        }
        return best; 
        

    }
};
