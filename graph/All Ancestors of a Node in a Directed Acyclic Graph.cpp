// All Ancestors of a Node in a Directed Acyclic Graph

// You are given a positive integer n representing the number of nodes of a Directed Acyclic Graph (DAG). The nodes are numbered from 0 to n - 1 (inclusive).

// You are also given a 2D integer array edges, where edges[i] = [fromi, toi] denotes that there is a unidirectional edge from fromi to toi in the graph.

// Return a list answer, where answer[i] is the list of ancestors of the ith node, sorted in ascending order.

// A node u is an ancestor of another node v if u can reach v via a set of edges.

 

// Example 1:


// Input: n = 8, edgeList = [[0,3],[0,4],[1,3],[2,4],[2,7],[3,5],[3,6],[3,7],[4,6]]
// Output: [[],[],[],[0,1],[0,2],[0,1,3],[0,1,2,3,4],[0,1,2,3]]
// Explanation:
// The above diagram represents the input graph.
// - Nodes 0, 1, and 2 do not have any ancestors.
// - Node 3 has two ancestors 0 and 1.
// - Node 4 has two ancestors 0 and 2.
// - Node 5 has three ancestors 0, 1, and 3.
// - Node 6 has five ancestors 0, 1, 2, 3, and 4.
// - Node 7 has four ancestors 0, 1, 2, and 3.
// Example 2:


// Input: n = 5, edgeList = [[0,1],[0,2],[0,3],[0,4],[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]
// Output: [[],[0],[0,1],[0,1,2],[0,1,2,3]]
// Explanation:
// The above diagram represents the input graph.
// - Node 0 does not have any ancestor.
// - Node 1 has one ancestor 0.
// - Node 2 has two ancestors 0 and 1.
// - Node 3 has three ancestors 0, 1, and 2.
// - Node 4 has four ancestors 0, 1, 2, and 3.


// ***DFS solution***
class Solution {
public:
    void dfs(int ancestor, int node, vector<vector<int>>& adj, vector<int>& visit, vector<vector<int>>& ans){
        visit[node] = 1;

        for(auto it : adj[node]){
            // if it not visited yet thats means it also have an ancestor who is our 'ancestor'. add that in ans then perform dfs to 'it'
            if(!visit[it]){
                ans[it].push_back(ancestor);
                dfs(ancestor, it, adj, visit, ans);
            }
        }

    }

    vector<vector<int>> getAncestors(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);

        for(auto it : edges){
            int u = it[0];
            int v = it[1];

            adj[u].push_back(v);
        }

        vector<vector<int>> ans(n);
        // predefind its space

        for(int i = 0; i< n; i++){
            vector<int> visit(n, 0);
            dfs(i, i, adj, visit, ans);
        }

        return ans;
    }
};

// ***BFS solution***
class Solution {
public:
    void bfs(int ancestor, int node, vector<vector<int>>& adj, vector<int>& visit, vector<vector<int>>& ans){
        queue<int> q;
        // we actually don't need to store like {ancestor, node}. ancestor will always already be there in bfs
        q.push(node);
        visit[node] = 1;

        while(!q.empty()){
            int n = q.front();
            q.pop();

            for(auto it : adj[n]){
                if(!visit[it]){
                    // not visited and we can go it. so it has an ancestor
                    ans[it].push_back(ancestor);
                    visit[it] = 1;
                    q.push(it);
                }
            }
        }

    }

    vector<vector<int>> getAncestors(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);

        for(auto it : edges){
            int u = it[0];
            int v = it[1];

            adj[u].push_back(v);
        }

        vector<vector<int>> ans(n);
        // predefind its space

        for(int i = 0; i< n; i++){
            vector<int> visit(n, 0);
            bfs(i, i, adj, visit, ans);
        }

        return ans;
    }
};