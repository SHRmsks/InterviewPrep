// ── Paste 1 at 10:23 ──
/*
// Definition for a QuadTree node.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;
    
    Node() {
        val = false;
        isLeaf = false;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = _topLeft;
        topRight = _topRight;
        bottomLeft = _bottomLeft;
        bottomRight = _bottomRight;
    }
};
*/

class Solution {
public:

    Node* DFS(vector<vector<int>>& grid, int i, int j, int len){
        if (len ==1 ) return new Node(grid[i][j], true); 
        int l = len/2 ;
        if(l<=0) return nullptr;
        bool leaf = true; 
        int v = -1; 
        for (int m =0; m< len; m++){
            for (int n =0; n <len; n++){
                if (v == -1) {
                    v = grid[i+m][j+n] ;
                    continue; 
                }
                if(grid[i+m][j+n]!=v) {
                    leaf = false;
                    break; 
                }
            }
        }
        Node* n = new Node(v, leaf); 
        n-> topLeft = DFS(grid,i, j, l); 
        n -> topRight = DFS(grid, i, j+l, l); 
        n-> bottomLeft = DFS(grid,i+l, j, l); 
        n -> bottomRight = DFS(grid, i+l, j+l, l); 
        return n; 
    }
    Node* construct(vector<vector<int>>& grid) {
     
      return   DFS(grid, 0, 0, grid.size()); 
    }
};

// ── Paste 2 at 10:24 ──
/*
// Definition for a QuadTree node.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;
    
    Node() {
        val = false;
        isLeaf = false;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = _topLeft;
        topRight = _topRight;
        bottomLeft = _bottomLeft;
        bottomRight = _bottomRight;
    }
};
*/

class Solution {
public:

    Node* DFS(vector<vector<int>>& grid, int i, int j, int len){
        if (len ==1 ) return new Node(grid[i][j], true); 
        int l = len/2 ;
        if(l<=0) return nullptr;
        bool leaf = true; 
        int v = -1; 
        for (int m =0; m< len; m++){
            for (int n =0; n <len; n++){
                if (v == -1) {
                    v = grid[i+m][j+n] ;
                    continue; 
                }
                if(grid[i+m][j+n]!=v) {
                    leaf = false;
                    break; 
                }
            }
        }
        
        Node* n = new Node(v, leaf); 
        if (leaf) return n; 
        n-> topLeft = DFS(grid,i, j, l); 
        n -> topRight = DFS(grid, i, j+l, l); 
        n-> bottomLeft = DFS(grid,i+l, j, l); 
        n -> bottomRight = DFS(grid, i+l, j+l, l); 
        return n; 
    }
    Node* construct(vector<vector<int>>& grid) {
     
      return   DFS(grid, 0, 0, grid.size()); 
    }
};
