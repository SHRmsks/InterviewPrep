// ── Paste 1 at 20:23 ──
```cpp
struct Node {
    Node* ch[26] ={}; 
    bool end =false; 
};

class Trie{
    Node* root = new Node();
public: 
    void insert(string& s){
        Node* p = root; 
        for (char c: s) {
           if(!p-> ch[c-'a']) p-> ch[c-'a'] = new Node();
           p = p-> ch[c-'a']; 
        }
        p-> end =true; 
    }
    bool search (string& s, int idx){
        Node* p = root;
        for (int i = idx; i< s.size(); i++ ){
            char c = s[i]; 

            if (c =='.'){
                for (int j ='a'; j<= 'z'; j++){
                    if (p-> ch[j-'a']&& search(s, i+1)) return true;  
                }
                return false; 
            }
            else if ( !p-> ch[c-'a']) return false; 
            p = p-> ch[c-'a']; 
        }
        return p-> end; 
    }
    };

class WordDictionary {
public:
Trie* trie = new Trie(); 

    WordDictionary() {
        
    }
    
    void addWord(string word) {
        trie-> insert(word); 
    }
    
    bool search(string word) {
        return trie->search (word,0); 
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */ not sure where is worng on the recusion 
```

// ── Paste 2 at 20:23 ──
```cpp
struct Node {
    Node* ch[26] ={}; 
    bool end =false; 
};

class Trie{
    Node* root = new Node();
public: 
    void insert(string& s){
        Node* p = root; 
        for (char c: s) {
           if(!p-> ch[c-'a']) p-> ch[c-'a'] = new Node();
           p = p-> ch[c-'a']; 
        }
        p-> end =true; 
    }
    bool search (string& s, int idx, Node* p){
        
        for (int i = idx; i< s.size(); i++ ){
            char c = s[i]; 

            if (c =='.'){
                for (int j ='a'; j<= 'z'; j++){
                    if (p-> ch[j-'a']&& search(s, i+1, p-> ch[j-'a'])) return true;  
                }
                return false; 
            }
            else if ( !p-> ch[c-'a']) return false; 
            p = p-> ch[c-'a']; 
        }
        return p-> end; 
    }
    };

class WordDictionary {
public:
Trie* trie = new Trie(); 

    WordDictionary() {
        
    }
    
    void addWord(string word) {
        trie-> insert(word); 
    }
    
    bool search(string word) {
        Node* p = new Node(); 
        return trie->search (word,0, p); 
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */ not working
```

// ── Paste 3 at 20:23 ──
struct Node {
    Node* ch[26] ={}; 
    bool end =false; 
};

class Trie{
    Node* root = new Node();
public: 
    void insert(string& s){
        Node* p = root; 
        for (char c: s) {
           if(!p-> ch[c-'a']) p-> ch[c-'a'] = new Node();
           p = p-> ch[c-'a']; 
        }
        p-> end =true; 
    }
    bool search (string& s, int idx, Node* p){
        
        for (int i = idx; i< s.size(); i++ ){
            char c = s[i]; 

            if (c =='.'){
                for (int j ='a'; j<= 'z'; j++){
                    if (p-> ch[j-'a']&& search(s, i+1, p-> ch[j-'a'])) return true;  
                }
                return false; 
            }
            else if ( !p-> ch[c-'a']) return false; 
            p = p-> ch[c-'a']; 
        }
        return p-> end; 
    }

    bool searchWrapper(string& s){
        Node* p = root; 
        return search(s, 0, p); 
    }
    };

class WordDictionary {
public:
Trie* trie = new Trie(); 

    WordDictionary() {
        
    }
    
    void addWord(string word) {
        trie-> insert(word); 
    }
    
    bool search(string word) {
       
        return trie->searchWrapper (word); 
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */
