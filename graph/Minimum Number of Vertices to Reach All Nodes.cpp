// Minimum Number of Vertices to Reach All Nodes

// Given a directed acyclic graph, with n vertices numbered from 0 to n-1, and an array edges where edges[i] = [fromi, toi] represents a directed edge from node fromi to node toi.

// Find the smallest set of vertices from which all nodes in the graph are reachable. It's guaranteed that a unique solution exists.

// Notice that you can return the vertices in any order.

 

// Example 1:



// Input: n = 6, edges = [[0,1],[0,2],[2,5],[3,4],[4,2]]
// Output: [0,3]
// Explanation: It's not possible to reach all the nodes from a single vertex. From 0 we can reach [0,1,2,5]. From 3 we can reach [3,4,2,5]. So we output [0,3].


class Solution {
public:
    void dfs(int node, vector<vector<int>>& adj, vector<int>& visit){
        visit[node] = 1;

        for(auto it: adj[node]){
            if(!visit[it]){
                dfs(it, adj, visit);
            }
        }
    }

    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        vector<int> indegree(n, 0);
        // we have to perform dfs traversal to the nodes who have indegree 0

        for(int i = 0; i < edges.size(); i++){
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
            indegree[v]++;
        }

        vector<int> visit(n, 0), ans;

        for(int i = 0; i< indegree.size(); i++){
            if(indegree[i] == 0){
            if(!visit[i]){
                dfs(i, adj, visit);
                ans.push_back(i);
            }
            }
        }

        return ans;
    }
};