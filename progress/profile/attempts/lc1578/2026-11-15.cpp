// ── Paste 1 at 10:03 ──
class Solution {
public:
    int minCost(string colors, vector<int>& neededTime) {
       int curMax = neededTime[0], totalMax = 0, total =neededTime[0]; 
        for (int i =1; i<colors.size(); i++){
            if (colors[i]!=colors[i-1]) {
              
                totalMax += curMax; 
               
                total += neededTime[i]; 
                curMax= neededTime[i];    
            }
            else {
                curMax = max(curMax, neededTime[i]); 
                total+= neededTime[i]; 
            }
        }
        
        return total-totalMax-curMax; 
    }

};
