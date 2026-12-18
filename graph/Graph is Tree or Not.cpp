// Graph is Tree or Not

// Given an undirected graph with V vertices numbered from 0 to V - 1 and an edge list edges[][], where each edge is represented as [u, v], indicating an edge between vertices u and v, check whether the graph is a tree.

// Return true if the graph is a tree; otherwise, return false.

// Note: The input graph can have self-loops and multiple edges.

// Examples:

// Input: V = 4, edges = [[0, 1], [0, 2], [1, 2], [2, 3]]
 
// Output: false
// Explanation: The graph contains a cycle, therefore it is not a tree.
// Input: V = 4, edges = [[0, 1], [1, 2], [2, 3]]
 
// Output: true
// Explanation: Every node is connected and the graph has no cycles, so it is a tree.


class Solution {
  public:
    void dfs(int node, vector<vector<int>>& adj, vector<int>& visit){
        visit[node] = 1;
        
        for(auto it : adj[node]){
            if(!visit[it]){
                dfs(it, adj, visit);
            }
        }
    }
    
    bool isTree(int V, vector<vector<int>> &edges) {
        vector<vector<int>> adj(V);
        int totalEdges = edges.size();
        
        for(int i = 0; i< edges.size(); i++){
            int u = edges[i][0];
            int v = edges[i][1];
            
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        // incase of tree we will have n-1 edges for n nodes
        if(totalEdges != V-1) return false;
        
        // to create a cycle we have to use any one of edges to create cycle
        // which also disconnect a node. and in tree there should alway each node connected
        // so if we perform bfs traversal then in one traversal all node should be marked as visited.
        
        vector<int> visit(V, 0);
        int cnt = 0;
        
        for(int i = 0; i< V; i++){
            if(!visit[i]){
                dfs(i, adj, visit);
                cnt++;
            }
        }
        
        if(cnt > 1){
            return false;
        }
        
        return true;
    }
};