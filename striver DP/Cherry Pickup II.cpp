//Cherry Pickup II

// You are given a rows x cols matrix grid representing a field of cherries where grid[i][j] represents the number of cherries that you can
// collect from the (i, j) cell.

// You have two robots that can collect cherries for you:

// Robot #1 is located at the top-left corner (0, 0), and
// Robot #2 is located at the top-right corner (0, cols - 1).
// Return the maximum number of cherries collection using both robots by following the rules below:

// From a cell (i, j), robots can move to cell (i + 1, j - 1), (i + 1, j), or (i + 1, j + 1).
// When any robot passes through a cell, It picks up all cherries, and the cell becomes an empty cell.
// When both robots stay in the same cell, only one takes the cherries.
// Both robots cannot move outside of the grid at any moment.
// Both robots should reach the bottom row in grid.

// Input: grid = [[3,1,1],[2,5,1],[1,5,5],[2,1,1]]
// Output: 24
// Explanation: Path of robot #1 and #2 are described in color green and blue respectively.
// Cherries taken by Robot #1, (3 + 2 + 5 + 2) = 12.
// Cherries taken by Robot #2, (1 + 5 + 5 + 1) = 12.
// Total of cherries: 12 + 12 = 24.

class Solution {
public:
    int helper(int i, int j1, int j2, int n, int m, vector<vector<int>>& grid){
        // when the robot are not inside the grid
        if(j1 < 0 || j1 >= m || j2 < 0 || j2 >= m) return -1e8;

        // reaches at last
        if(i == n-1){
            // both reaches at the same destination
            if(j1 == j2){
                return grid[i][j1];
            }
            else{
                return grid[i][j1] + grid[i][j2];
            }
        }
        // base condition end--

        int maxVal = 0;

        // (3 x 3 conditions)
        for(int nj1 = -1; nj1 <= 1; nj1++){
            for(int nj2 = -1; nj2 <= 1; nj2++){
                int newJ1 = j1 + nj1;
                int newJ2 = j2 + nj2;

                // if both of them in same position then pick the vlaue only once
                if(j1 == j2){
                    maxVal = max(maxVal, grid[i][j1] + helper(i+1, newJ1, newJ2, n, m, grid));
                }
                else{
                    maxVal = max(maxVal, grid[i][j1] + grid[i][j2] + helper(i+1, newJ1, newJ2, n, m, grid));
                }
            }
        }

        return maxVal;

    }

    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        return helper(0, 0, m-1, n, m, grid);
        // helper(i, j1, j2)
    }
};

// TC = o(3^n * 3^n), SC = o(n)


// memorization: TC = o(n^3), sc = o(n) + o(n ^ 3)

class Solution {
public:
    int helper(int i, int j1, int j2, int n, int m, vector<vector<int>>& grid, vector<vector<vector<int>>>& dp){
        // when the robot are not inside the grid
        if(j1 < 0 || j1 >= m || j2 < 0 || j2 >= m) return -1e8;

        // reaches at last
        if(i == n-1){
            // both reaches at the same destination
            if(j1 == j2){
                return grid[i][j1];
            }
            else{
                return grid[i][j1] + grid[i][j2];
            }
        }
        // base condition end--
        if(dp[i][j1][j2] != -1) return dp[i][j1][j2];


        int maxVal = 0;

        // (3 x 3 conditions)
        for(int nj1 = -1; nj1 <= 1; nj1++){
            for(int nj2 = -1; nj2 <= 1; nj2++){
                int newJ1 = j1 + nj1;
                int newJ2 = j2 + nj2;
                int val = -1e8;

                // if both of them in same position then pick the vlaue only once
                if(j1 == j2){
                    val = grid[i][j1];
                }
                else{
                    val = grid[i][j1] + grid[i][j2];
                }

                maxVal = max(maxVal, val + helper(i+1, newJ1, newJ2, n, m, grid, dp));
            }
        }

        dp[i][j1][j2] = maxVal;
        return maxVal;

    }

    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(m, vector<int>(m, -1)));

        return helper(0, 0, m-1, n, m, grid, dp);
        // helper(i, j1, j2)
    }
};


// Tabulation: tc = o(n ^ 3), SC = o(n ^ 3)

class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(m, vector<int>(m, 0)));

        // base condition
        for(int j1 = 0; j1 < m; j1++){
            for(int j2 = 0; j2 < m; j2++){
                // they end at same positioin
                if(j1 == j2){
                    dp[n-1][j1][j2] = grid[n-1][j1];
                }
                else{
                    dp[n-1][j1][j2] = grid[n-1][j1] + grid[n-1][j2];
                }
            }
        }


        for(int i = n-2; i>= 0; i--){
            for(int j1 = 0; j1 < m; j1++){
                for(int j2 = 0; j2 < m; j2++){
                    // same code as dp
                    int maxVal = 0;

                    for(int nj1 = -1; nj1 <= 1; nj1++){
                        for(int nj2 = -1; nj2 <= 1; nj2++){
                            int newJ1 = j1 + nj1;
                            int newJ2 = j2 + nj2;
                            int val = -1e8;

                            if(j1 == j2){
                                val = grid[i][j1];
                            }
                            else{
                                val = grid[i][j1] + grid[i][j2];
                            }

                            if(newJ1 >= 0 && newJ1 < m && newJ2 >= 0 && newJ2 < m){
                                maxVal = max(maxVal, val + dp[i+1][newJ1][newJ2]);
                            }
                        }
                    }

                    dp[i][j1][j2] = maxVal;
                }
            }
        }

        return dp[0][0][m-1];
        // i starts with 0, j1 starts with 0, j2 starts with m-1
    }
};


// space optimization: TC = o(n ^ 3) * 9, SC = o(n ^ 2)

class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> front(m, vector<int>(m, 0));

        // base condition
        for(int j1 = 0; j1 < m; j1++){
            for(int j2 = 0; j2 < m; j2++){
                // they end at same positioin
                if(j1 == j2){
                    front[j1][j2] = grid[n-1][j1];
                }
                else{
                    front[j1][j2] = grid[n-1][j1] + grid[n-1][j2];
                }
            }
        }


        for(int i = n-2; i>= 0; i--){
            vector<vector<int>> current(m, vector<int>(m, 0));
            for(int j1 = 0; j1 < m; j1++){
                for(int j2 = 0; j2 < m; j2++){
                    // same code as dp
                    int maxVal = 0;

                    for(int nj1 = -1; nj1 <= 1; nj1++){
                        for(int nj2 = -1; nj2 <= 1; nj2++){
                            int newJ1 = j1 + nj1;
                            int newJ2 = j2 + nj2;
                            int val = -1e8;

                            if(j1 == j2){
                                val = grid[i][j1];
                            }
                            else{
                                val = grid[i][j1] + grid[i][j2];
                            }

                            if(newJ1 >= 0 && newJ1 < m && newJ2 >= 0 && newJ2 < m){
                                maxVal = max(maxVal, val + front[newJ1][newJ2]);
                            }
                        }
                    }

                    current[j1][j2] = maxVal;
                }
            }

            front = current;
        }

        return front[0][m-1];
    }
};