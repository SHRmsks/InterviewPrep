// ── Paste 1 at 16:54 ──
class Solution {
public:
unordered_map<int, char>seen; 
    bool DFS(unordered_map<int, vector<int>>& mp, int i, vector<int>& st){
       seen[i] ='1'; 
      
       for(int x : mp[i]){
            if (seen[x] =='1') return true;
            if (seen[x]=='2') continue; 
            if (DFS(mp, x, st)) return true;  
       }
       seen[i]='2'; 
     st.push_back(i); 
       return false; 
    }
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        unordered_map<int, vector<int>> mp; 
        for (auto& x: prerequisites){
            int a = x[0], b= x[1]; 
            mp[b].push_back(a); 
        }
        vector<int>st; 
        for (int i =0; i< numCourses; i++){
            if (seen[i]=='2') continue; 
            if (DFS(mp, i, st)) return {}; 
        }
        reverse(st.begin(), st.end());
        return st; 
    }
};
