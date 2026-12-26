// ── Paste 1 at 11:42 ──
class Solution {
public:
    int minCost(string colors, vector<int>& neededTime) {
        char color = colors[0]; int t =0, curMin=0; 
      for (int i =1; i< colors.size(); i++){
         if (colors[i]!= color) {
            t += curMin; 
            curMin = 0; 
            color = colors[i];
            }
         else {
            curMin = min (curMin, min(neededTime[i], neededTime[i-1])); 
         }  
      }  
       t+= curMin; 
       return t; 
    }
};

// ── Paste 2 at 11:46 ──
class Solution {
public:
    int minCost(string colors, vector<int>& neededTime) {
        char color = colors[0]; int t=0, runS =neededTime[0], runMax = neededTime[0]; 
      for (int i =1; i< colors.size(); i++){
         if (colors[i]!= color) {
                t+= runS -runMax;
                runSum = neededTime[i];
                runMax = neededTime[i]; 
            }
         else {
            runS += neededTime[i]; 
            runMax = max(runMax, neededTime[i]); 
         }  
      }  
       t+=runS -runMax;
       return t; 
    }
};

// ── Paste 3 at 11:47 ──
class Solution {
public:
    int minCost(string colors, vector<int>& neededTime) {
         int t=0, runS =neededTime[0], runMax = neededTime[0]; 
      for (int i =1; i< colors.size(); i++){
         if (colors[i]!= colors[i-1]) {
                t+= runS -runMax;
                runS = neededTime[i];
                runMax = neededTime[i]; 
            }
         else {
            runS += neededTime[i]; 
            runMax = max(runMax, neededTime[i]); 
         }  
      }  
       t+=runS -runMax;
       return t; 
    }
};
