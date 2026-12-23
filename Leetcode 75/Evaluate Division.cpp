// Evaluate Division

// You are given an array of variable pairs equations and an array of real numbers values, where equations[i] = [Ai, Bi] and values[i] represent the equation Ai / Bi = values[i]. Each Ai or Bi is a string that represents a single variable.

// You are also given some queries, where queries[j] = [Cj, Dj] represents the jth query where you must find the answer for Cj / Dj = ?.

// Return the answers to all queries. If a single answer cannot be determined, return -1.0.

// Note: The input is always valid. You may assume that evaluating the queries will not result in division by zero and that there is no contradiction.

// Note: The variables that do not occur in the list of equations are undefined, so the answer cannot be determined for them.

 

// Example 1:

// Input: equations = [["a","b"],["b","c"]], values = [2.0,3.0], queries = [["a","c"],["b","a"],["a","e"],["a","a"],["x","x"]]
// Output: [6.00000,0.50000,-1.00000,1.00000,-1.00000]
// Explanation: 
// Given: a / b = 2.0, b / c = 3.0
// queries are: a / c = ?, b / a = ?, a / e = ?, a / a = ?, x / x = ? 
// return: [6.0, 0.5, -1.0, 1.0, -1.0 ]
// note: x is undefined => -1.0
// Example 2:

// Input: equations = [["a","b"],["b","c"],["bc","cd"]], values = [1.5,2.5,5.0], queries = [["a","c"],["c","b"],["bc","cd"],["cd","bc"]]
// Output: [3.75000,0.40000,5.00000,0.20000]
// Example 3:

// Input: equations = [["a","b"]], values = [0.5], queries = [["a","b"],["b","a"],["a","c"],["x","y"]]
// Output: [0.50000,2.00000,-1.00000,-1.00000]


class Solution {
public:
    double dfs(string start, string end, unordered_map<string, vector<pair<string, double>>>& adj, unordered_map<string, int>& visit){
        if(start == end) return 1;

        visit[start] = 1;

        for(auto it : adj[start]){
            string adjNode = it.first;
            double weight = it.second;

            if(visit.find(adjNode) == visit.end()){
                double res = dfs(adjNode, end, adj, visit);
                // if any of the recursion value is not -1 then return it with weight
                if(res != -1){
                    return weight * res;
                }
            }
        }

        // if we sill not get the value then we have to return -1
        return -1;
    }

    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        // a / b = 2 && b / c = 3 then a / c = 6
        // it like a graph or connections like a = 2b but latter wwe will get 'b' value also
        //  b= 3c. so,   a-> b -> c the total path 6
        // a-> b the weight is 2 and b -> c the weight is 3
        // if we go reverse then c -> b -> a then the answer should be 1/6.
        // so our graph should be directional

        int n = values.size();

        unordered_map<string, vector<pair<string, double>>> adj;

        for(int i = 0; i< n; i++){
            string u = equations[i][0];
            string v = equations[i][1];

            adj[u].push_back({v, values[i]});
            adj[v].push_back({u, 1.0/values[i]});
        }

        // next find value of quaries
        vector<double> ans;

        for(int i = 0; i< queries.size(); i++){
            string start = queries[i][0];
            string end = queries[i][1];
            
            if(adj.find(start) == adj.end() || adj.find(end) == adj.end()){
                ans.push_back(-1);
            }
            else{
                // vector<int> visit(26, 0);
                unordered_map<string, int> visit;
                ans.push_back(dfs(start, end, adj, visit));
            }
        }
        
        return ans;
    }
};