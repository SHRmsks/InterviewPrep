// ── Paste 1 at 10:59 ──
/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr; 
        deque<Node*> q, newq;
        q.push_back(node); 
        Node* newr = new Node(node-> val); 
        newq.push_back(newr); 
        while (!q.empty()){
            auto& oc = q.front(); 
            auto& nc = newq.front(); 
            newq.pop_front(); 
            q.pop_front();
            
            for (auto& n : oc -> neighbors) {
                Node* newn = new Node(n-> val); 
                nc-> neighbors.push_back( newn ); 
                q.push_back(n); 
                newq.push_back(newn); 
            }
            
        }
        return newr; 
    }
};

// ── Paste 2 at 11:06 ──
/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr; 
        deque<Node*> q, newq;
        q.push_back(node); 
        Node* newr = new Node(node-> val); 
        newq.push_back(newr); 
      
        unordered_map<Node*, Node*> mp; 
        while (!q.empty()){
            auto& oc = q.front(); 
            auto& nc = newq.front(); 
            newq.pop_front(); 
          
            mp[oc] =nc; 
            q.pop_front();
            
            for (auto& n : oc -> neighbors) {
                if (mp.count(n)) {
                    nc-> neighbors.push_back( mp[n] ); 
                    continue; 
                }


                
                Node* newn = new Node(n-> val); 
                nc-> neighbors.push_back( newn ); 
                q.push_back(n); 
                newq.push_back(newn); 
                mp[n] = newn; 
            }
            
        }
        return newr; 
    }
};

// ── Paste 3 at 11:07 ──
/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr; 
        deque<Node*> q, newq;
        q.push_back(node); 
        Node* newr = new Node(node-> val); 
        newq.push_back(newr); 
      
        unordered_map<Node*, Node*> mp; 
        while (!q.empty()){
            auto oc = q.front(); 
            auto nc = newq.front(); 
            newq.pop_front(); 
          
            mp[oc] =nc; 
            q.pop_front();
            
            for (auto& n : oc -> neighbors) {
                if (mp.count(n)) {
                    nc-> neighbors.push_back( mp[n] ); 
                    continue; 
                }


                
                Node* newn = new Node(n-> val); 
                nc-> neighbors.push_back( newn ); 
                q.push_back(n); 
                newq.push_back(newn); 
                mp[n] = newn; 
            }
            
        }
        return newr; 
    }
};
