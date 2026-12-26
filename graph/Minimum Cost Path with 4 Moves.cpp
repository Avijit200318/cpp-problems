// Minimum Cost Path with 4 Moves

// Given a square matrix grid[][], each cell of which contains an integer cost that represents a cost to traverse through that cell, we need to find a path from the top left cell to the bottom right cell by which the total cost incurred is minimum.  From the cell (i,j) we can go (i,j-1), (i, j+1), (i-1, j), (i+1, j).  

// Examples :

// Input: grid[][] = [[9, 4, 9, 9], [6, 7, 6, 4], [8, 3, 3, 7], [7, 4, 9, 10]]
// Output: 43
// Explanation: The minimum cost is 9 + 4 + 7 + 3 + 3 + 7 + 10 = 43.
// Input: grid[][] = [[4, 4], [3, 7]]
// Output: 14
// Explanation: The minimum cost is- 4 + 3 + 7 = 14.
// Constraints:

// 1 ≤ grid.size(), grid[i][j] ≤ 500
// grid[i].size() = grid.size()


class Solution {
  public:
    int minimumCostPath(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
        
        dist[0][0] = grid[0][0];
        pq.push({grid[0][0], {0, 0}});
        
        vector<int> delRow = {-1, 0, 1, 0};
        vector<int> delCol = {0, 1, 0, -1};
        
        while(!pq.empty()){
            auto temp = pq.top();
            pq.pop();
            int dis = temp.first;
            int row = temp.second.first;
            int col = temp.second.second;
            
            if(dis > dist[row][col]) continue;
            
            for(int i = 0; i< 4; i++){
                int r = row + delRow[i];
                int c = col + delCol[i];
                
                if(r >= 0 && r < n && c >= 0 && c < m){
                    if(dist[r][c] > dis + grid[r][c]){
                        dist[r][c] = dis + grid[r][c];
                        pq.push({dist[r][c], {r, c}});
                    }
                }
            }
        }
        
        return dist[n-1][m-1];
    }
};