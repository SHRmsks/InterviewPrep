// ── Paste 1 at 17:45 ──
class Solution {
public:
    int strStr(string haystack, string needle) {
        for (int i=0; i <= haystack.size()- needle.size() ;i++){
            if (haystack.substr(i, needle.size()) == needle) return i; 
        }

        return -1;
    }
};

// ── Paste 2 at 17:46 ──
class Solution {
public:
    int strStr(string haystack, string needle) {
        if (haystack.size() < needle.size()) return -1; 
        for (int i=0; i <= haystack.size()- needle.size() ;i++){
            if (haystack.substr(i, needle.size()) == needle) return i; 
        }

        return -1;
    }
};
