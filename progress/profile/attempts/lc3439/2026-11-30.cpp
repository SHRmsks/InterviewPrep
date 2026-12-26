// ── Paste 1 at 10:37 ──
class Solution {
public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime, vector<int>& endTime) {
        vector<int> gaps(startTime.size()+1, 0);
        gaps[0] = startTime[0]-0; 
        startTime.push_back(eventTime); 
        for (int i = 1; i< startTime.size(); i++){
            gaps[i]= startTime[i]- endTime[i-1]; 
        }
        int ans =0, prev =0; 

        for (int i =0; i<= gaps.size()-(k+1); i++){
            if (i==0) {
                for (int j =0; j< k+1; j++){
                    prev+= gaps[i+j]; 
                }
                ans = max(ans, prev); 
            }
            else{
                prev= prev - gaps[i-1] + gaps[i+k];
                ans = max(ans, prev); 
            }

        }
        return ans; 
    }
};
