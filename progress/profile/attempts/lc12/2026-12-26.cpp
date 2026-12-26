// ── Paste 1 at 18:34 ──
class Solution {
public:
    string intToRoman(int num) {
      
        string x =""; 
        vector<int> b= {1000, 900,  500, 400, 100, 90, 50, 40, 10 , 9, 5, 4,  1}; 
        vector<string> c = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX","V", "IV",  "I"};
        int i =0; 
        while(num >0){
            int m = num/b[i];
            
            for (int j=0;j<m;j++)
                x+=c[i]; 
           
            num = num %b[i]; 
            i++;
        }
        return x;

    }
};
