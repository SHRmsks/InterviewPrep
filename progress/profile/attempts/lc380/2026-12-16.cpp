// ── Paste 1 at 10:29 ──
```cpp
class RandomizedSet {
public:
unordered_map<int, int> mp;
vector<int> arr; 
    RandomizedSet() {
         
    }
    
    bool insert(int val) {
       if( mp.count(val)) return false;

        mp[val] = mp.size();
        arr[mp.size()] = val; 
        return true;
    }
    
    bool remove(int val) {
        if(!mp.count(val)) return false; 
     
           
            mp[arr.back()]= mp[val]; 
            arr[mp[val]] = arr.back(); 
            mp.erase(val);
            return true; 
        
    }
    
    int getRandom() {
        return arr[rand()%mp.size()]; 
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */
```

 where is wrong cannot tell

// ── Paste 2 at 10:29 ──
class RandomizedSet {
public:
unordered_map<int, int> mp;
vector<int> arr; 
    RandomizedSet() {
         
    }
    
    bool insert(int val) {
     
       if( mp.count(val)) return false;

        mp[val] = arr.size();
    

        arr.push_back(val); 
        return true;
    }
    
    bool remove(int val) {
   
        if(!mp.count(val)) return false; 
     
           
            mp[arr.back()]= mp[val]; 
            arr[mp[val]] = arr.back(); 
            mp.erase(val);
            arr.pop_back(); 
            return true; 
        
    }
    
    int getRandom() {
        return arr[rand()%mp.size()]; 
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */
