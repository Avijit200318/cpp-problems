// Graph Diameter

// Given an undirected connected graph with V vertices numbered from 0 to V - 1, represented as an adjacency list adj[][], where adj[u] contains all vertices directly connected to vertex u.

// Find the diameter of the graph. Diameter of a graph is the number of edges in the longest path between any two vertices in the graph.

// Note: The graph does not contain any cycles.

// Examples:

// Input: adj[][] = [[1, 4], [0, 3, 2], [1, 5], [1], [0], [2]]
    
// Output: 4
// Explanation: The longest path in the graph is from vertices 4 to vertices 5 (4 -> 0 -> 1 -> 2 -> 5).
// Input: adj[][] = [[2, 4, 3], [3, 6], [0], [0, 1, 5], [0], [3], [1]]
    
// Output: 4
// Explanation: The longest path in the graph is from vertices 2 to vertices 6 (2 -> 0 -> 3 -> 1 -> 6).


class Solution {
  public:
    pair<int, int> bfs(int node, vector<vector<int>>& adj){
        int n = adj.size();
        vector<int> visit(n, 0);
        vector<int> dist(n, INT_MAX);
        queue<int> q;
        
        q.push(node);
        dist[node] = 0;
        
        int maxDis = 0;
        int endNode = -1;
        
        while(!q.empty()){
            int node = q.front();
            q.pop();
            
            if(dist[node] != INT_MAX){
                for(auto it : adj[node]){
                    int adjNode = it;
                    
                    if(dist[node] + 1 < dist[adjNode]){
                        q.push(adjNode);
                        dist[adjNode] = dist[node] + 1;
                        
                        // when we get a new max distance then update the maxDis and stroe the endNode.
                        if(maxDis < dist[adjNode]){
                            maxDis = dist[adjNode];
                            endNode = adjNode;
                        }
                    }
                }
            }
        }
        
        return {endNode, maxDis};
    }
  
    int diameter(vector<vector<int>>& adj) {
        // find a single terminal node using dfs or bfs
        // then using that terminal node again perform dfs or bfs. then we will get another highest distance of ternimal node
        
        pair<int, int> it = bfs(0, adj);
        // {node, distance}
        
        int terminalNode = it.first;
        pair<int, int> it1 = bfs(terminalNode, adj);
        
        return it1.second;
    }
};