// ── Paste 1 at 11:54 ──
class Node{
public: 
    Node* child[26]; 
    bool end; 
    Node(){
        for (int i =0; i< 26; i++) child[i] = nullptr; 
        end = false;
    }
}; 
class WordDictionary {
public:
Node* root = new Node(); 
    WordDictionary() {
        
    }
    
    void addWord(string word) {
        Node* tmp = root; 
        for (char c : word){
            if (!tmp-> child[c-'a'])   
                tmp->child[c-'a'] = new Node();
            tmp = tmp->child[c-'a']; 
        }
        tmp-> end = true; 
    }
    
    bool check(string& word , Node* tmp, int idx){
        if (idx ==word.size()) return tmp-> end; 
        if (word[idx]== '.') {
            for (int i =0; i< 26; i++){ 
                if (tmp-> child[i]){
                    tmp = tmp -> child[i]; 
                   if( check(word, tmp, idx+1)) return true;
                } 
            }
        }
        else{
            if (!tmp->child[word[idx]-'a']) return false; 
            tmp = tmp-> child[word[idx]-'a']; 
            return check (word, tmp, idx+1); 
        }
        return false; 

    }


    bool search(string word) {
        Node* tmp = root;
        return check (word, tmp, 0 ); 
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */

// ── Paste 2 at 11:59 ──
class Node{
public: 
    Node* child[26]; 
    bool end; 
    Node(){
        for (int i =0; i< 26; i++) child[i] = nullptr; 
        end = false;
    }
}; 
class WordDictionary {
public:
Node* root = new Node(); 
    WordDictionary() {
        
    }
    
    void addWord(string word) {
        Node* tmp = root; 
        for (char c : word){
            if (!tmp-> child[c-'a'])   
                tmp->child[c-'a'] = new Node();
            tmp = tmp->child[c-'a']; 
        }
        tmp-> end = true; 
    }
    
    bool check(string& word , Node* tmp, int idx){
        if (idx ==word.size()) return tmp-> end; 
        if (word[idx]== '.') {
            for (int i =0; i< 26; i++){ 
                if (tmp-> child[i]){
                   if( check(word, tmp -> child[i], idx+1)) return true;
                } 
            }
        }
        else{
            if (!tmp->child[word[idx]-'a']) return false; 
            tmp = tmp-> child[word[idx]-'a']; 
            return check (word, tmp, idx+1); 
        }
        return false; 

    }


    bool search(string word) {
        Node* tmp = root;
        return check (word, tmp, 0 ); 
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */
