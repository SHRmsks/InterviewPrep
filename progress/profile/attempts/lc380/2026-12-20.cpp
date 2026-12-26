// ── Paste 1 at 16:23 ──
class RandomizedSet {
public:
unordered_map<int, int> mp; 
vector<int> v; 

    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if (!mp.count(val)) {
            mp[val]= v.size();   v.push_back(val); 
            return true; 
        }
        return false; 
      
    }
    
    bool remove(int val) {
        if (!mp.count(val)) return false; 
        int last = v.back();
        v[mp[val]] = last; 
        v.pop_back(); 
        return true;
    }
    
    int getRandom() {
        return v[rand() % v.size()]; 
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */

// ── Paste 2 at 16:24 ──
class RandomizedSet {
public:
unordered_map<int, int> mp; 
vector<int> v; 

    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if (!mp.count(val)) {
            mp[val]= v.size();   v.push_back(val); 
            return true; 
        }
        return false; 
      
    }
    
    bool remove(int val) {
        if (!mp.count(val)) return false; 
        int last = v.back();
        v[mp[val]] = last; 
        mp.erase(val); 
        v.pop_back(); 
        return true;
    }
    
    int getRandom() {
        return v[rand() % v.size()]; 
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */

// ── Paste 3 at 16:27 ──
class RandomizedSet {
public:
unordered_map<int, int> mp; 
vector<int> v; 

    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if (!mp.count(val)) {
            mp[val]= v.size();   v.push_back(val); 
            return true; 
        }
        return false; 
      
    }
    
    bool remove(int val) {
        if (!mp.count(val)) return false; 
        int last = v.back();
        v[mp[val]] = last; 
        mp[last] = mp[val];
        mp.erase(val); 
        v.pop_back(); 
        return true;
    }
    
    int getRandom() {
        return v[rand() % v.size()]; 
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */
