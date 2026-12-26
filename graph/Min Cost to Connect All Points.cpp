// Min Cost to Connect All Points

// You are given an array points representing integer coordinates of some points on a 2D-plane, where points[i] = [xi, yi].

// The cost of connecting two points [xi, yi] and [xj, yj] is the manhattan distance between them: |xi - xj| + |yi - yj|, where |val| denotes the absolute value of val.

// Return the minimum cost to make all points connected. All points are connected if there is exactly one simple path between any two points.

// Input: points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
// Output: 20
// Explanation: 




//**** */ using prim's algo****

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        // we have to find all the edges and then we can use prim's algo
        // the MST will be our answer

        vector<vector<pair<int, int>>> adj(n);
        // we will store all the edges and distance in this adj list

        for(int i = 0; i< n; i++){
            for(int j = 0; j< n; j++){
                if(i == j) continue;

                int dis = abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]);
                adj[i].push_back({j, dis});
                // unordered graph but since this loop goes to all the combinations like (0, 1) and (1, 0) so we don't have to add both direction here. it will added automatically later
            }
        }


        // prims algo
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        vector<int> visit(n, 0);

        pq.push({0, 0});
        int sum = 0;

        while(!pq.empty()){
            auto temp = pq.top();
            pq.pop();
            int weight = temp.first;
            int node = temp.second;

            if(visit[node] == 1) continue;
            visit[node] = 1;
            sum += weight;

            for(auto it : adj[node]){
                int adjNode = it.first;
                int w = it.second;

                pq.push({w, adjNode});
            }
        }

        return sum;
    }
};


// ** using DisjointSet**
class DisjointSet{
    public:
    vector<int> parent, size;
    
    DisjointSet(int n){
        parent.resize(n+1, 0);
        size.resize(n+1, 1);
        
        for(int i = 1; i<= n; i++){
            parent[i] = i;
        }
    }
    
    int findPar(int node){
        if(parent[node] == node) return node;
        
        return parent[node] = findPar(parent[node]);
    }
    
    void unionBySize(int u, int v){
        int ulp_u = findPar(u);
        int ulp_v = findPar(v);
        
        if(ulp_u == ulp_v) return;
        
        if(size[ulp_u] < size[ulp_v]){
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else{
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};

class Solution {
  public:
    int minCost(vector<vector<int>>& houses) {
        int n = houses.size();
        
        vector<vector<int>> adjM;
        
        for(int i = 0; i< n; i++){
            for(int j = 0; j< n; j++){
                if(i == j) continue;
                
                int dist = abs(houses[i][0] - houses[j][0]) + abs(houses[i][1] - houses[j][1]);
                adjM.push_back({dist, i, j});
            }
        }
        
        
        // kruskal algo
        DisjointSet ds(n);
        
        sort(adjM.begin(), adjM.end());
        int sum = 0;
        
        for(auto it: adjM){
            int w = it[0];
            int u = it[1];
            int v = it[2];
            
            if(ds.findPar(u) != ds.findPar(v)){
                sum += w;
                ds.unionBySize(u, v);
            }
        }
        
        return sum;
    }
};