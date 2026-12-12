// Minimum Weight Cycle

// Given an undirected and weighted graph represented by an adjacency list adj[][][], where adj[u] contains pairs [v, w] representing an edge between vertices u and v with weight w.

// Find the minimum weight cycle in the graph and return its total weight.

// Note: The graph is guaranteed to contain at least one cycle.

// Examples:

// Input: adj[][][] = [[[1, 2], [4, 3]], [[0, 2], [2, 2], [3, 1], [4, 1]], [[1, 2], [3, 4]], [[1, 1], [2, 4]], [[1, 1], [0, 3]]]

// Output: 6
// Explanation: 

// Minimum-weighted cycle is  0 -> 1 -> 4 -> 0 with a total weight of 6(2 + 1 + 3).


class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>> &adj) {
      // we will remove the direct edge between u - v. then we will see the
      // shortes distance between u and v if we find a shortes distance then we
      // will add the weight of the edge that we remove before and that will be
      // the minimum weight of the cycle

        int ans = INT_MAX;

      // traverse all the edges
      for (int i = 0; i < adj.size(); i++) {
        for (auto it : adj[i]) {
          int u = i;
          int v = it[0];
          int w = it[1];

          // distra algo
          int n = adj.size();
          priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
          vector<int> dist(n, 1e9);

        //   dist[0] = 0;
        //   pq.push({0, 0});
          dist[u] = 0;
          pq.push({0, u});

          while (!pq.empty()) {
            int node = pq.top().second;
            int dis = pq.top().first;
            pq.pop();
            
            if (dis > dist[node]) continue;

            for (auto it : adj[node]) {
              int adjNode = it[0];
              int adjDis = it[1];
              
                //   if we get the edge that we remove first then just continue
                if(node == u && adjNode == v && adjDis == w || node == v && adjNode == u && adjDis == w){
                    continue;
                }
                // extra condition to avoid the creation of cycle or the edge we theoritically removed.

              if (adjDis + dis < dist[adjNode]) {
                dist[adjNode] = adjDis + dis;
                pq.push({dist[adjNode], adjNode});
              }
            }
          }
          
        //   now we will check (u->v) what is the minimum distance dist[v]
        // if the distance still infinite means there is no loop. only single path between u and v. that we thoritically removed first.
        if(dist[v] != 1e9){
            ans = min(ans, dist[v] + w);
        }
        }
      }
      return ans;
    }
};