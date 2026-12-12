// Minimum Height Roots

// Given an undirected graph with tree characteristics, consisting of V vertices numbered from 0 to V-1, represented by an adjacency list adj[][], where adj[u] contains all vertices connected to vertex u.

// Any vertex can be chosen as the root of the tree. Find all the vertices that, when chosen as the root, result in the minimum possible height of the tree.

// Note: The height of a rooted tree is defined as the maximum number of edges on the path from the root to any leaf node. Return the resulting vertices in any order.

// Examples: 

// Input: adj[][] = [[2], [2], [0, 1, 3], [2, 4], [3]]
   
// Output: [2, 3]
// Explanation: If we choose vertices 2 or 3 as the root, the resulting tree has the minimum possible height, which is 2.
  
// Input: adj[][] = [[1, 2, 3], [0], [0], [0]]
   
// Output: [0]
// Explanation: Only vertex 0 as root gives the minimum possible height, which is 1.


class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        // *** similar to topological sort method
        
        //st1: find allt he terminal or leaf nodes
        // to find them we need to check there indegree. since thsi is undirected graph
        // the indegree of node 1 will be the leaf nodes. insert them into queeus
        
        // st2: we will remove theis leaf node untill there remain 1 or 2 nodes.
        // we will pop element from q and remove the indegree if it became 1 then queh that node into queue
    
        int n = adj.size();
        if(n == 1) return {0};
        
        vector<int> indegree(n, 0);
        queue<int> q;
        
        for(int i = 0; i< n; i++){
            indegree[i] = adj[i].size();
            
            // nodes with indegre 1 will be the leaf node here
            if(adj[i].size() == 1){
                q.push(i);
            }
        }
        
        
        int totalNode = n;
        
        while(totalNode > 2){
            // we will remove all the leaf nodes from graph so total nodes count will decrease
            totalNode -= q.size();
            int qSize = q.size();
            
            while(qSize--){
                int node = q.front();
                q.pop();
                
                for(auto it : adj[node]){
                    indegree[it]--;
                    
                    if(indegree[it] == 1){
                        q.push(it);
                    }
                }
            }
        }
        
        
        vector<int> ans;
        
        while(!q.empty()){
            int a = q.front();
            q.pop();
            
            ans.push_back(a);
        }
        
        return ans;
    }
};