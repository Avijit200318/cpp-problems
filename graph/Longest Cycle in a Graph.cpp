// Longest Cycle in a Graph

// You are given a directed graph of n nodes numbered from 0 to n - 1, where each node has at most one outgoing edge.

// The graph is represented with a given 0-indexed array edges of size n, indicating that there is a directed edge from node i to node edges[i]. If there is no outgoing edge from node i, then edges[i] == -1.

// Return the length of the longest cycle in the graph. If no cycle exists, return -1.

// A cycle is a path that starts and ends at the same node.


class Solution {
public:
    void dfs(int node, int count, vector<vector<int>>& adj, vector<int>& visit, vector<int>& pathVisit, vector<int>& depth, int& ans){
        visit[node] = 1;
        pathVisit[node] = 1;
        depth[node] = count;

        // if there is multiple cycle we have to check all the cycle. because of that the function is void instead of bool. which will return when we find a single cycle
        for(auto it : adj[node]){
            if(!visit[it]){
                dfs(it, count+1, adj, visit, pathVisit, depth, ans);
            }
            else if(pathVisit[it] == 1){
                // cycle then update the ans
                ans = max(ans, count+1 - depth[it]);
            }
        }

        pathVisit[node] = 0;
    }

    int longestCycle(vector<int>& edges) {
        int n = edges.size();

        vector<vector<int>> adj(n);

        for(int i = 0; i< n; i++){
            int u = i;
            int v = edges[i];
            
            // v == -1 means there is no edge avoid that in adj matrix
            if(v != -1){
                adj[u].push_back(v);
            }
        }

        // we need a depth to store the depth value of each node
        // when we revisit that node we will just see the difference of same node depth. that is the maximum cycle length.
        vector<int> visit(n, 0), depth(n, 0);
        vector<int> pathVisit(n, 0);

        int ans = -1;

        for(int i = 0; i< n; i++){
            if(!visit[i]){
                // set the count as 1
                dfs(i, 1, adj, visit, pathVisit, depth, ans);
            }
        }

        return ans;
    }
};