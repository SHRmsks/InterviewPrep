// ── Paste 1 at 11:01 ──
class Node{
public: 
    int val;
    int key;
    Node* prev;
    Node* next; 
    Node(int v, int k){
        val = v; 
        key = k; 
        prev = nullptr; 
        next = nullptr; 
    }
};


class LRUCache {
public:
    Node* front;
    Node* end; 
    int cap; 
    unordered_map<int, Node*> mp;

    LRUCache(int capacity) {
        cap = capacity;
        front = new Node(1e9, 1e9);
        end = new Node(1e9, 1e9); 
        front -> next = end; 
        end -> prev = front; 
    }

    void removeNode(Node* node){
        node -> prev -> next = node-> next; 
        node-> next -> prev = node -> prev; 
        node-> next = nullptr;
        node -> prev = nullptr; 
        cap++; 
    }

    void insertFront(Node* node){
        front -> next -> prev = node;
        node-> next = front-> next; 
        front -> next = node; 
        node -> prev = front; 
        cap --; 
    }
    
    int get(int key) {
        if (mp.count(key)){
            Node* n = mp[key]; 
            removeNode(n); 
            insertFront(n); 
            return n-> val; 
        }
        return -1; 
    }
    
    void put(int key, int value) {
        if (mp.count(key)){
            Node* n = mp[key]; 
            n-> val = value; 
            removeNode(n);
            insertFront(n); 
        }
        else {
            Node* n = new Node(value, key); 
           if (cap ==0){
             Node* vic = end-> prev;
             mp.erase(vic->key); 
             removeNode(vic); 
           }
            mp[key] =n; 
            insertFront(n); 
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
