// Unique Paths

// There is a robot on an m x n grid. The robot is initially located at the top-left corner (i.e., grid[0][0]). The robot tries to move to the bottom-right corner (i.e., grid[m - 1][n - 1]). The robot can only move either down or right at any point in time.

// Given the two integers m and n, return the number of possible unique paths that the robot can take to reach the bottom-right corner.

// The test cases are generated so that the answer will be less than or equal to 2 * 109.

// Input: m = 3, n = 7
// Output: 28
// Example 2:

// Input: m = 3, n = 2
// Output: 3
// Explanation: From the top-left corner, there are a total of 3 ways to reach the bottom-right corner:
// 1. Right -> Down -> Down
// 2. Down -> Down -> Right
// 3. Down -> Right -> Down
 

class Solution {
public:
    int helper(int i, int j){
        if(i == 0 && j == 0) return 1;
        if(i < 0 || j < 0) return 0;


        int up = helper(i-1, j);
        int left = helper(i, j-1);
        
        return up + left;
    }

    int uniquePaths(int m, int n) {
        return helper(m-1, n-1);
    }
};


// Memorization: TC = o(n * m), SC = o((n - 1) + (m - 1)) + o(n * m)
class Solution {
public:
    int helper(int i, int j, vector<vector<int>>& dp){
        if(i == 0 && j == 0) return 1;
        if(i < 0 || j < 0) return 0;

        if(dp[i][j] != -1) return dp[i][j];

        int up = helper(i-1, j, dp);
        int left = helper(i, j-1, dp);
        
        dp[i][j] = up + left;
        return dp[i][j];
    }

    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m, vector<int>(n, -1));
        return helper(m-1, n-1, dp);
    }
};


// Tabulation: TC = o(n * m), SC = o(n * m)
class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m, vector<int>(n, 0));
        dp[0][0] = 1;

        for(int i = 0; i< m; i++){
            for(int j = 0; j< n; j++){
                if(i == 0 && j == 0) continue;

                int up = 0;
                int left = 0;

                if(i > 0){
                    up = dp[i-1][j];
                }

                if(j > 0){
                    left = dp[i][j-1];
                }

                dp[i][j] = up + left;
            }
        }

        return dp[m-1][n-1];
    }
};

// optimization: TC =O(N * M), SC = O(2M)
class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<int> prev(n, 0);

        for(int i = 0; i< m; i++){
            vector<int> temp(n, 0);
            for(int j = 0; j< n; j++){
                if(i == 0 && j == 0){
                    temp[0] = 1;
                    continue;
                }

                int up = 0;
                int left = 0;

                if(i > 0){
                    up = prev[j];
                }

                if(j > 0){
                    left = temp[j-1];
                }

                temp[j] = up + left;
            }
            prev = temp;
        }

        return prev[n-1];
    }
};


// more optimize way
class Solution {
  public:
    int uniquePaths(vector<vector<int>> &grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<int> prev(m, 0);
        if(grid[0][0] == 1) return 0;
        
        for(int i = 0; i< n; i++){
            vector<int> temp(m, 0);
            for(int j = 0; j< m; j++){
                if(i == 0 && j == 0){
                    temp[j] = 1;
                    continue;
                }
                
                if(grid[i][j] == 1) continue;
                
                int up = 0;
                int left = 0;
                
                if(i > 0){
                    up = prev[j];
                }
                
                if(j > 0){
                    left = temp[j-1];
                }
                
                temp[j] = up + left;
            }
            prev = temp;
        }
        
        return prev[m-1];
    }
};