// Bridge edge in Graph

// Given an undirected graph with V vertices numbered from 0 to V-1 and edges represented by 2d array edges[][], where edges[i]=[u,v] represents the edge between the vertices u and v. Determine whether a specific edge between two vertices (c, d) is a bridge.

// Note:

// An edge is called a bridge if removing it increases the number of connected components of the graph.
// if there’s only one path between c and d (which is the edge itself), then that edge is a bridge.


class Solution {
	private:
	int timer = 1;
	// set it 1 then we will increase it
	public:
	void dfs(int node, int parent, vector<vector<int>> & adj, vector<int>& visit, vector<int>& time, vector<int>& low, set<pair<int, int>>& st) {
		visit[node] = 1;
		time[node] = timer;
		low[node] = timer;
		
		timer++;
		
		for (auto it : adj[node]) {
			// if it is parent where it actually came from ignore it
			if (it == parent)
				continue;
			
			if (!visit[it]) {
				// if not visit then dfs and go
				dfs(it, node, adj, visit, time, low, st);
				// after this dfs is done for node it. we need to chceck minimum of low
				low[node] = min(low[node], low[it]);
				// then we need to check are they bridge or not (node --- it)
				if (low[it] > time[node]) {
					// means it bridge
					st.insert({it, node});
				}
			}
			else {
				// if it already visited then change the low only.
				low[node] = min(low[node], low[it]);
			}
		}
	}
	
	bool isBridge(int V, vector<vector<int>> &edges, int c, int d) {
		vector<vector<int>> adj(V);

          for(auto it : edges){
              int u = it[0];
              int v = it[1];

              adj[u].push_back(v);
              adj[v].push_back(u);
          }

          vector<int> visit(V, 0);
          vector<int> time(V), low(V);

          set<pair<int, int>> st;


            // the graph may be disconnected one so we need to check all the nodes  
            for(int i = 0; i< V; i++){
                if(!visit[i]){
                    dfs(i, -1, adj, visit, time, low, st);
                }
            }
          
          
          
          bool a = st.find({c, d}) != st.end();
          bool b = st.find({d, c}) != st.end();
          
          if(a || b){
              return true;
          }
          
          return false;
	}
};
