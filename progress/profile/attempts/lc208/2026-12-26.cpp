// ── Paste 1 at 19:05 ──
 Node* tmp = root; 
        for (char c: word){
            if (!tmp-> child[c-'a']) return false;
            tmp = tmp-> child[c-'a']; 
        }
