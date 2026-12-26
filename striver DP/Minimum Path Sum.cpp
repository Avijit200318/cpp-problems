// Minimum Path Sum

// Given a m x n grid filled with non-negative numbers, find a path from top left to bottom right, which minimizes the sum of all numbers along its path.

// Note: You can only move either down or right at any point in time.

 

// Example 1:


// Input: grid = [[1,3,1],[1,5,1],[4,2,1]]
// Output: 7
// Explanation: Because the path 1 → 3 → 1 → 1 → 1 minimizes the sum.
// Example 2:

// Input: grid = [[1,2,3],[4,5,6]]
// Output: 12


class Solution {
public:
    int helper(int i, int j, vector<vector<int>>& grid){
        if(i == 0 && j == 0) return grid[0][0];
        if(i < 0 || j< 0) return 1e6;
        // since constraint say grid highest value will be 200.

        int up = grid[i][j] + helper(i-1, j, grid);
        int left = grid[i][j] + helper(i, j-1, grid);

        return min(up, left);
    }

    int minPathSum(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        return helper(n-1, m-1, grid);
    }
};



// Memorization: 
class Solution {
public:
    int helper(int i, int j, vector<vector<int>>& grid, vector<vector<int>>& dp){
        if(i == 0 && j == 0) return grid[0][0];
        if(i < 0 || j< 0) return 1e6;
        // since constraint say grid highest value will be 200.
        if(dp[i][j] != -1) return dp[i][j];

        int up = grid[i][j] + helper(i-1, j, grid, dp);
        int left = grid[i][j] + helper(i, j-1, grid, dp);

        dp[i][j] = min(up, left);
        return min(up, left);
    }

    int minPathSum(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> dp(n, vector<int>(m, -1));

        return helper(n-1, m-1, grid, dp);
    }
};


// Tabulation:
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> dp(n, vector<int>(m, 0));

        dp[0][0] = grid[0][0];

        for(int i = 0; i< n; i++){
            for(int j = 0; j< m; j++){
                if(i == 0 && j == 0) continue;

                int up = INT_MAX;
                int left = INT_MAX;

                if(i > 0){
                    up = grid[i][j] + dp[i-1][j];
                }

                if(j > 0){
                    left = grid[i][j] + dp[i][j-1];
                }

                dp[i][j] = min(up, left);
            }
        }

        return dp[n-1][m-1];
    }
};


// more optimize
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<int> prev(m, 0);


        for(int i = 0; i< n; i++){
            vector<int> temp(m, 0);
            for(int j = 0; j< m; j++){
                if(i == 0 && j == 0){
                    temp[j] = grid[i][j];
                    continue;
                }

                int up = INT_MAX;
                int left = INT_MAX;

                if(i > 0){
                    up = grid[i][j] + prev[j];
                }

                if(j > 0){
                    left = grid[i][j] + temp[j-1];
                }

                temp[j] = min(left, up);
            }

            prev = temp;
        }

        return prev[m-1];
    }
};