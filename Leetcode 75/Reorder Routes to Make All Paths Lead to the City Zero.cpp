// Reorder Routes to Make All Paths Lead to the City Zero

// There are n cities numbered from 0 to n - 1 and n - 1 roads such that there is only one way to travel between two different cities (this network form a tree). Last year, The ministry of transport decided to orient the roads in one direction because they are too narrow.

// Roads are represented by connections where connections[i] = [ai, bi] represents a road from city ai to city bi.

// This year, there will be a big event in the capital (city 0), and many people want to travel to this city.

// Your task consists of reorienting some roads such that each city can visit the city 0. Return the minimum number of edges changed.

// It's guaranteed that each city can reach city 0 after reorder.

 

// Example 1:


// Input: n = 6, connections = [[0,1],[1,3],[2,3],[4,0],[4,5]]
// Output: 3
// Explanation: Change the direction of edges show in red such that each node can reach the node 0 (capital).
// Example 2:


// Input: n = 5, connections = [[1,0],[1,2],[3,2],[3,4]]
// Output: 2
// Explanation: Change the direction of edges show in red such that each node can reach the node 0 (capital).
// Example 3:

// Input: n = 3, connections = [[1,0],[2,0]]
// Output: 0
 

class Solution {
public:
    void dfs(int node, vector<vector<int>>& adj, vector<int>& visit, int& cnt){
        visit[node] = 1;

        for(auto it : adj[node]){
            // it may happens we get it a -ve node so use abs()
            if(!visit[abs(it)]){
                // if we reached here to real edge means we need to update that edge. it > 0 then +1 else if it my created edges with -ve it then just + 0.
                cnt += it > 0? 1: 0;
                dfs(abs(it), adj, visit, cnt);
            }
        }
    }

    int minReorder(int n, vector<vector<int>>& connections) {
        vector<vector<int>> adj(n);

        for(auto it: connections){
            int u = it[0];
            int v = it[1];

            // we will make this grpah bidirectional. since we want to move from 0 to all the edges
            // actual edges will +ve destination and new edges will be -ve destination
            // when we are traversing we will check did we use the actual edge, if we thats means the edge is oppositve we need to change that so perform cnt++. if we using -ve edge thats means we are going using our own edge no need to do anything

            // normal edge
            adj[u].push_back(v);

            // new edge to make the graph bidirectional
            adj[v].push_back(-u);
        }

        vector<int> visit(n, 0);
        int cnt = 0;
        
        dfs(0, adj, visit, cnt);

        return cnt;
    }
};