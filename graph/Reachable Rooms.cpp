// Reachable Rooms

// Given a directed graph with n rooms and unidirectional gates represented by a 2D array gates[][], where each gate connects one room to another, find the number of rooms that are reachable from all other rooms.

// A room is considered reachable from another room if there exists a direct gate or a path consisting of one or more gates connecting them.

// Return the total number of rooms that can be reached from every other room.

// Examples:

// Input: n = 5, gates[][] = [[1, 2], [2, 3], [3, 4], [4, 3], [5, 4]]
// Output: 2
// Explanation: Vertices 3 and 4 are reachable from all rooms.
 
// Rooms 3 and 4 form a cycle, so each of them is reachable from the other. Also, rooms 1, 2, and 5 can reach this group of rooms. 
// Input: n = 2, gates[][] = [[1, 2]]
// Output: 1
// Explanation: There is a directed gate from room 1 to room 2. Therefore, room 2 is reachable from every other room, whereas room 1 is not reachable from room 2. Hence, the answer is 1.



// ***approach***
// from any point if we can reach v node then if we reverse all the edges then we can travers all the nodes.
// first create reverse graph

// traverse the reverse graph and find the last Start node

// check if the last startnode is the node from we can reach all the nodes in the reverse graph. if not posible there is no node present that we can reach from all the other nodes return 0.

// then run a traversal in normal graph using the laststart node as source and count how many element it can traverse. that is our ans

class Solution {
  private:
    void dfs(int node, vector<vector<int>>& graph, vector<int>& visited, int& count) {
        visited[node] = 1;
        count++;
        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, graph, visited, count);
            }
        }
    }

  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        // Step 1: Build both original graph and reversed graph (1-based indexing)
        vector<vector<int>> adj(n + 1);
        vector<vector<int>> revAdj(n + 1);

        for (const auto& gate : gates) {
            int u = gate[0];
            int v = gate[1];
            adj[u].push_back(v);
            revAdj[v].push_back(u); // Reversed edge
        }

        // Step 2: Find the last-finishing node (candidate mother vertex) in revAdj
        vector<int> visited(n + 1, 0);
        int lastFinished = -1;
        int dummyCount = 0;

        for (int i = 1; i <= n; i++) {
            if (!visited[i]) {
                dfs(i, revAdj, visited, dummyCount);
                lastFinished = i;
            }
        }

        // Step 3: Verify that lastFinished can reach ALL n rooms in revAdj
        fill(visited.begin(), visited.end(), 0);
        int reachableInRev = 0;
        dfs(lastFinished, revAdj, visited, reachableInRev);

        if (reachableInRev != n) {
            return 0; // No room is reachable from all other rooms
        }

        // Step 4: Count all rooms in lastFinished's SCC using the original graph
        // (Any room reachable from lastFinished in adj is also reachable from all rooms)
        fill(visited.begin(), visited.end(), 0);
        int ans = 0;
        dfs(lastFinished, adj, visited, ans);

        return ans;
    }
};