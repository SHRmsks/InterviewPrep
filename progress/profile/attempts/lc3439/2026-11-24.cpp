// ── Paste 1 at 10:30 ──
class Solution {
public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime, vector<int>& endTime) {
        vector<int> window;
        for (int i =0; i< startTime.size(); i++){
            if (i==0 && startTime[i]-0 != 0) window.push_back(startTime[i]-0);
            else if (startTime[i]- endTime[i-1]!=0) window.push_back(startTime[i]- endTime[i-1]); 
        }
        if (eventTime- endtime.end()!=0)
        window.push_back(eventTime- endtime.end()); 

        int best = INT_MIN; 
        for (int i =1; i<=k ; i++){
            int curr =0; 
            for (int j =0; j< window.size()-i ; j++){
                if (j ==0){
                    for (int m =0; m< i; m++){
                        curr += window[j+m]; 
                    }
                }
                else {
                    curr = curr - window[j-1] + window[j+i]; 
                }
                best = max(best, curr); 
            }
        }
        return best; 
    }
};

// ── Paste 2 at 10:52 ──
class Solution {
public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime, vector<int>& endTime) {
        vector<int> window;
        for (int i =0; i< startTime.size(); i++){
            if (i==0) window.push_back(startTime[i]-0);
            else  window.push_back(startTime[i]- endTime[i-1]); 
        }
        window.push_back(eventTime- endTime.back()); 

       

        int best = 0, curr=0;

        for (int r =0; r < window.size() ; r++){
                curr += window[r];
                if (r> k){
                    curr -= window[r-k-1]; 
                }
                if (r>=k) best =max(best, curr); 
            }

        return best; 
    }
};
