// ── Paste 1 at 14:46 ──
class Solution {
public:
    double helper(double x, int n){
        if (n==0) return 1; 
        double t = helper(x, n/2);
        if (n%2==0) return t* t; 
        else return x*t*t;
   
    }
    double myPow(double x, int n) {
        long long N=n;
     if (N >=0)return helper(x, N);else return 1/(double)helper(x, -N); 
    }
};

// ── Paste 2 at 15:39 ──
class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
      
        vector<string> ans; 
        int i = 0; 
        while (i < words.size()){
            vector<string> tmp;
            int curr =0; 
            while (i < words.size() && curr + (int)words[i].size()+ tmp.size() <= maxWidth){
                 tmp.push_back(words[i]);
                 curr += (int)words[i++].size();
            }

            string x =""; 
            int left = maxWidth-curr ;
            if(i == (int)words.size()){
                for (int i=0; i <(int)tmp.size()-1; i++){
                x+= tmp[i]; 
                x+=" ";
                left --; 
            }
                x+= tmp.back();
                 while (left -- >0)
                    x+= " "; 
                ans.push_back(x); 
                return ans; 
            }
           
            if ((int)tmp.size() ==1 ) {
                x+= tmp.back();
                while (left -- >0)
                    x+= " "; 
                ans.push_back(x);
                continue;
            }
            int left_end = left/ ((int)tmp.size()-1); 
            int more = left% ((int)tmp.size()-1); 
          
            for (int i=0; i <more; i++){
                x+= tmp[i]; 
                int e = left_end+1; 
                while (e-- >0)
                    x+=" "; 
                
            }
            for (int i=more; i <(int)tmp.size()-1; i++){
                x+= tmp[i]; 
                int e = left_end; 
                while (e-- >0)
                    x+=" "; 
            }
            x+= tmp.back(); 
            ans.push_back(x); 
        }
        return ans;
    }
};
