// ── Paste 1 at 16:39 ──
class Solution {
public:
unordered_map<int, char> seen; 
    bool DFS( unordered_map<int, vector<int>>& mp, int a){
     
        seen[a] = '1'; 
        for (auto& i: mp[a]){

          
                if (seen[i] == '1') return true;
                if (seen[i]=='2') continue; 
                if (DFS(mp, i)) return true; 
            
        }  
        seen[a] ='2';
        return false; 
    }
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        unordered_map<int, vector<int>> mp; 

        for (auto& x: prerequisites){
            int a = x[0], b=x[1]; 
            mp[b].push_back(a); 
        }
        for (int i=0 ; i <numCourses; i++){
            if (seen[i] =='2') continue; 
                if (DFS(mp, i)) return false; 
        }
        return true; 
        
    }
};
