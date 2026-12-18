// Euler Circuit and Path


// An Eulerian Path is a path in a graph that visits every edge exactly once. An Eulerian Circuit is an Eulerian Path that starts and ends at the same vertex.

// Given an undirected graph represented by an adjacency list adj[][], where adj[i] contains all vertices connected to vertex i by an edge, determine whether the graph contains an Eulerian Path or an Eulerian Circuit.

// Return 2 if the graph contains an Eulerian Circuit.
// Return 1 if the graph contains an Eulerian Path but not an Eulerian Circuit.
// Return 0 if the graph contains neither.
// Examples

// Input: adj[][] = [[1, 2], [0, 2], [0, 1]]

// Output: 2
// Explanation: Following is an eulerian circuit in the mentioned graph: 1 -> 2 -> 0 -> 1
// Input: adj[][] = [[1, 2], [0], [0]]

// Output: 1
// Explanation: Following is an eulerian path in the mentioned graph: 1 -> 0 -> 2
// Constraints:

// 1 ≤ adj.size() ≤ 105
// 0 ≤ adj[i][j] < adj.size()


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
    
    bool isConnected(vector<vector<int>>& adj, vector<int>& indegree){
        int node = -1;
        int n = indegree.size();
        
        for(int i = 0; i< n; i++){
            if(indegree[i] > 0){
                node = i;
                break;
            }
        }
        
        if(node == -1){
            // means all the node are separated there is no edge.
            return true;
        }
        
        vector<int> visit(n, 0);
        dfs(node, adj, visit);
        
        // if there is some vertices where we can't go in a single dfs traversal and there indegree is not 0. then 
        // the graph can't be euler circuit or path
        for(int i =0; i< n; i++){
            if(!visit[i] && indegree[i] > 0){
                return false;
            }
        }
        
        return true;
    }
  
    int isEulerCircuit(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> indegree(n, 0);
        
        // indegree calculation
        for(int i = 0; i< n; i++){
            indegree[i] = adj[i].size();
        }
        
        
        // check if the graph is fully connected or not
        // if the graph is not fully connected and separated verteces have indegree 0 then there is no problem
        // if if the separated verteces also have some edeges then we can't traverse all the edges in one go
        // that graph will not be eular circuit or path
        
        if(!isConnected(adj, indegree)) return 0;
        
        
        int countOddIndegree = 0;
        
        for(int i = 0; i< n; i++){
            if(indegree[i] % 2 == 1){
                countOddIndegree++;
            }
        }
        
        if(countOddIndegree == 0){
            return 2;
        }
        if(countOddIndegree > 2){
            return 0;
        }
        return 1;
    }
};