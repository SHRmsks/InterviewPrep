// ── Paste 1 at 10:04 ──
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
    unordered_map<Node*, Node*> mp; 
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr; 
        deque<Node*> oq; 
        deque<Node*> q; 
        oq.push_back(node) ;
        Node* root = new Node(node -> val);
        q.push_back(root); 
        mp[node] = root; 

        while (!oq.empty()){
            Node* oc = oq.front(); 
            Node* c = q.front(); 
            oq.pop_front();
            q.pop_front(); 
            for (Node* x : oc-> neighbors){
                if(!mp.count(x)) {
                    mp[x] = new Node(x -> val); 
                    oq.push_back(x); 
                    q.push_back(mp[x]); 
                }

                c-> neighbors.push_back(mp[x]); 
            }
        }
        return root; 
    }
};
