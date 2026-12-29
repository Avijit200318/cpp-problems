// Triangle

// Given a triangle array, return the minimum path sum from top to bottom.

// For each step, you may move to an adjacent number of the row below. More formally, if you are on index i on the current row, you may move
// to either index i or index i + 1 on the next row.

// Example 1:

// Input: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
// Output: 11
// Explanation: The triangle looks like:
//    2
//   3 4
//  6 5 7
// 4 1 8 3
// The minimum path sum from top to bottom is 2 + 3 + 5 + 1 = 11 (underlined above).
// Example 2:

// Input: triangle = [[-10]]
// Output: -10

class Solution {
public:
    int helper(int i, int j, int n, vector<vector<int>>& triangle){
        if(i == n-1) return triangle[n-1][j];

        int down = triangle[i][j] + helper(i+1, j, n, triangle);
        int diagonal = triangle[i][j] + helper(i+1, j+1, n, triangle);

        return min(down, diagonal);
    }

    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();

        return helper(0, 0, n, triangle);
    }
};
// TC = o(2 ^ n)

// Memorization: TC = o(n^2), sc = o(n) + o(n^2)
class Solution {
public:
    int helper(int i, int j, int n, vector<vector<int>>& triangle, vector<vector<int>>& dp){
        if(i == n-1) return triangle[n-1][j];
        if(dp[i][j] != INT_MAX) return dp[i][j];

        int down = triangle[i][j] + helper(i+1, j, n, triangle, dp);
        int diagonal = triangle[i][j] + helper(i+1, j+1, n, triangle, dp);

        dp[i][j] = min(down, diagonal);
        return min(down, diagonal);
    }

    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<vector<int>> dp(n, vector<int>(n, INT_MAX));
        // triangle have -ve value also so we choose INT_MAX to get minimum value

        return helper(0, 0, n, triangle, dp);
    }
};


// Tabulation: TC = o(n ^ n), sc = o(n ^ n)
class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<vector<int>> dp(n, vector<int>(n, INT_MAX));

        // base condition
        for(int j = 0; j< n; j++){
            dp[n-1][j] = triangle[n-1][j];
        }

        for(int i = n-2; i>= 0; i--){
            for(int j = i; j >= 0; j--){
                int down = triangle[i][j] + dp[i+1][j];
                int diagonal = triangle[i][j] + dp[i+1][j+1];

                dp[i][j] = min(down, diagonal);
            }
        }

        return dp[0][0];
    }
};

// more optimization: TC = o(n ^ n), SC = o(n)
class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<int> front(n, INT_MAX);

        // base condition
        for(int j = 0; j< n; j++){
            front[j] = triangle[n-1][j];
        }

        for(int i = n-2; i>= 0; i--){
            vector<int> temp(n);
            for(int j = i; j >= 0; j--){
                int down = triangle[i][j] + front[j];
                int diagonal = triangle[i][j] + front[j+1];

                temp[j] = min(down, diagonal);
            }
            front = temp;
        }

        return front[0];
    }
};