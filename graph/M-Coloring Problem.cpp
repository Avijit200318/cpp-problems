// M-Coloring Problem

// Given an undirected graph consisting of V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], and an integer m, check whether the graph can be colored using at most m different colors such that no two adjacent vertices have the same color.

// Note: The graph may be connected or disconnected.

// Examples:

// Input: adj[][] = [[1, 3, 2], [0, 3], [3, 0], [1, 2, 0]], m = 3
// Output: true
// Explanation: It is possible to color the given graph using 3 colors, for example, one of the possible ways vertices can be colored as follows:

// Vertex 0: Color 1
// Vertex 1: Color 2
// Vertex 2: Color 2
// Vertex 3: Color 3
// Input: adj[][] = [[1, 2], [0, 2], [0, 1]], m = 2
// Output: false
// Explanation: It is not possible to color the given graph using only 2 colors because vertices 0, 1, and 2 form a triangle.

class Solution {
  public:
    bool ifPossible(int node, vector<vector<int>> &mat, int col, vector<int>& color, int n){
        for(int i = 0; i< n; i++){
            // our node is not i, there will be a edge btweeen i and ndoe, if there color also same then false.
            if(node != i && mat[node][i] == 1 && color[i] == col){
                return false;
            }
        }
        return true;
    }
  
    bool helper(int node, vector<vector<int>> &mat, int n, int m, vector<int>& color){
        if(node == n) return true;
        
        for(int col = 1; col <= m; col++){
            if(ifPossible(node, mat, col, color, n)){
                color[node] = col;
                if(helper(node+1, mat, n, m, color)){
                    return true;
                }
                
                color[node] = 0;
            }
        }
        
        return false;
    }
  
    bool graphColoring(vector<vector<int>> &adj, int m) {
        int n = adj.size();
        vector<int> color(n, 0);
        
        // adj -> 2d matrix form
        // we can also use a for loop for search but it will increase tc in ifPossible().
        vector<vector<int>> mat(n, vector<int>(n, 0));
        
        for(int i = 0; i< n; i++){
            for(auto it : adj[i]){
                mat[i][it] = 1;
                mat[it][i] = 1;
            }
        }
        
        if(helper(0, mat, n, m, color)) return true;
        
        return false;
    }
};