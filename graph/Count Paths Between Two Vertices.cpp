// Count Paths Between Two Vertices

// Given a Directed Acyclic Graph (DAG) with V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], where adj[i] contains all vertices reachable from vertex i through a directed edge.

// You are also given two vertices u and v, count the total number of distinct paths from vertex u to vertex v. If no path exists between vertex u and vertex v, return 0.

// Note: Since the number of distinct paths can be very large, return modulo 109 + 7.

// Examples:

// Input: adj[][] = [[1, 2, 4], [3, 4], [4], [2], []], u = 0, v = 4
// Output: 4
// Explanation: 

// There are 4 paths from 0 to 4.
// 0 -> 4
// 0 -> 1 -> 4
// 0 -> 2 -> 4
// 0 -> 1 -> 3 -> 2 -> 4.
// Input: adj[][] = [[1, 3], [2, 3], [3], []], u = 0, v = 3
// Output: 3
// Explanation:

// There are 3 paths from 0 to 3.
// 0 -> 3
// 0 -> 1 -> 3
// 0 -> 1 -> 2 -> 3.


class Solution {
  public:
    int mod = 1e9 + 7;
    int dfs(int node, int target, vector<vector<int>>& adj, vector<int>& dp){
        if(dp[node] != -1) return dp[node];
        
        if(node == target) return 1;
        // if we find the target element then return 1
        
        long long path = 0;
        
        for(auto it : adj[node]){
            path += dfs(it, target, adj, dp);
        }
        
        dp[node] = path % mod;
        return path % mod;
        
    }
  
    int countPaths(vector<vector<int>> &adj, int u, int v) {
        int n = adj.size();
        vector<int> dp(n, -1);
        
        return dfs(u, v, adj, dp);
        
    }
};