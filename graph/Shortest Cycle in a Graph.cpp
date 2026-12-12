// Shortest Cycle in a Graph

// There is a bi-directional graph with n vertices, where each vertex is labeled from 0 to n - 1. The edges in the graph are represented by a given 2D integer array edges, where edges[i] = [ui, vi] denotes an edge between vertex ui and vertex vi. Every vertex pair is connected by at most one edge, and no vertex has an edge to itself.

// Return the length of the shortest cycle in the graph. If no cycle exists, return -1.

// A cycle is a path that starts and ends at the same node, and each edge in the path is used only once.

 

// Example 1:


// Input: n = 7, edges = [[0,1],[1,2],[2,0],[3,4],[4,5],[5,6],[6,3]]
// Output: 3
// Explanation: The cycle with the smallest length is : 0 -> 1 -> 2 -> 0 


class Solution {
public:
    int findShortestCycle(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);

        int ans = INT_MAX;

        for (auto it : edges) {
            int u = it[0];
            int v = it[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        for (int i = 0; i < n; i++) {
            for (auto it : adj[i]) {
                int u = i;
                int v = it;
                int w = 1;

                queue<int> q;
                vector<int> dist(n, 1e9);

                //   dist[0] = 0;
                //   q.push({0, 0});
                dist[u] = 0;
                q.push(u);

                while (!q.empty()) {
                    int node = q.front();
                    q.pop();

                    for (auto it : adj[node]) {
                        int adjNode = it;

                        //   if we get the edge that we remove first then just
                        //   continue
                        if (node == u && adjNode == v ||
                            node == v && adjNode == u) {
                            continue;
                        }
                        // extra condition to avoid the creation of cycle or the
                        // edge we theoritically removed.

                        if (dist[node] + 1 < dist[adjNode]) {
                            dist[adjNode] = dist[node] + 1;
                            q.push(adjNode);
                        }
                    }
                }

                if(dist[v] != 1e9){
                    ans = min(ans, dist[v] + w);
                }
            }
        }
        if(ans == INT_MAX) return -1;
        return ans;
    }
};