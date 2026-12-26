// Unique Paths in a Grid

// Given a 2d matrix grid[][] containing values 0 and 1 having the following meanings:

// 0 represents an open cell through which movement is allowed.
// 1 represents a blocked cell that cannot be traversed.
// Starting from the top-left cell (0, 0), find the total number of distinct paths to reach the bottom-right cell. From any cell, movement is allowed only in the right and down directions, and a path is valid only if it passes through open cells.

// Note: It is guaranteed that the answer fits within a 32-bit integer.

// Examples:

// Input: grid[][] = [[0, 0, 0], [0, 1, 0], [0, 0, 0]]
// Output: 2
// Explanation: There are two distinct paths from (0, 0) to (2, 2) while avoiding the blocked cell.
 
// Input: grid[][] = [[1, 0, 1]]
// Output: 0
// Explanation: There is no possible path to reach the end.


class Solution {
  public:
    int helper(int i, int j, vector<vector<int>>& grid){
        if(i == 0 && j == 0) return 1;
        if(i < 0 || j < 0) return 0;
        if(grid[i][j] == 1) return 0;
        
        int up = 0;
        int left = 0;
        
        if(i > 0){
            up = helper(i-1, j, grid);
        }
        
        if(j > 0){
            left = helper(i, j-1, grid);
        }
        
        return up + left;
    }
    
    int uniquePaths(vector<vector<int>> &grid) {
        int n = grid.size();
        int m = grid[0].size();
        if(grid[0][0] == 1) return 0;
        
        return helper(n-1, m-1, grid);
    }
};

// memorization: TC = O(N * M), SC = O((N-1) + (M-1)) + O(N * M)

class Solution {
  public:
    int helper(int i, int j, vector<vector<int>>& grid, vector<vector<int>>& dp){
        if(i == 0 && j == 0) return 1;
        if(i < 0 || j < 0) return 0;
        if(grid[i][j] == 1) return 0;
        if(dp[i][j] != -1) return dp[i][j];
        
        int up = 0;
        int left = 0;
        
        if(i > 0){
            up = helper(i-1, j, grid, dp);
        }
        
        if(j > 0){
            left = helper(i, j-1, grid, dp);
        }
        
        dp[i][j] = up + left;
        return up + left;
    }
    
    int uniquePaths(vector<vector<int>> &grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        if(grid[0][0] == 1) return 0;
        
        return helper(n-1, m-1, grid, dp);
    }
};


// Tabulization: 