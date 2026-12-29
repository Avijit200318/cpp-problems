// Minimum Falling Path Sum

// Given an n x n array of integers matrix, return the minimum sum of any falling path through matrix.

// A falling path starts at any element in the first row and chooses the element in the next row that is either directly below or diagonally left/right. Specifically, the next element from position (row, col) will be (row + 1, col - 1), (row + 1, col), or (row + 1, col + 1).

 

// Example 1:


// Input: matrix = [[2,1,3],[6,5,4],[7,8,9]]
// Output: 13
// Explanation: There are two falling paths with a minimum sum as shown.
// Example 2:


// Input: matrix = [[-19,57],[-40,-5]]
// Output: -59
// Explanation: The falling path with a minimum sum is shown.


class Solution {
public:
    int helper(int i, int j, int n, vector<vector<int>>& matrix){
        if(j < 0 || j >= n) return 1000;
        if(i == 0) return matrix[0][j];

        int left = matrix[i][j] + helper(i-1, j-1, n, matrix);
        int stright = matrix[i][j] + helper(i-1, j, n, matrix);
        int right = matrix[i][j] + helper(i-1, j+1, n, matrix);

        return min(left, min(right, stright));
    }

    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int ans = INT_MAX;

        for(int j = 0; j< n; j++){
            int a = helper(n-1, j, n, matrix);
            ans = min(ans, a);
        }

        return ans;
    }
};


// memorization: TC = o(n ^ 2), sc = o(n ^ 2) + o(n)
class Solution {
public:
    int helper(int i, int j, int n, vector<vector<int>>& matrix, vector<vector<int>>& dp){
        if(j < 0 || j >= n) return 1e6;
        if(i == 0) return matrix[0][j];
        if(dp[i][j] != INT_MIN) return dp[i][j];

        int left = matrix[i][j] + helper(i-1, j-1, n, matrix, dp);
        int stright = matrix[i][j] + helper(i-1, j, n, matrix, dp);
        int right = matrix[i][j] + helper(i-1, j+1, n, matrix, dp);

        dp[i][j] = min(left, min(right, stright));
        return min(left, min(right, stright));
    }

    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int ans = INT_MAX;

        for(int j = 0; j< n; j++){
            vector<vector<int>> dp(n, vector<int>(n, INT_MIN));
            // constraint is given the value of matrix will be till -100. so we can't set it -1

            int a = helper(n-1, j, n, matrix, dp);
            ans = min(ans, a);
        }

        return ans;
    }
};


// tabulation: Tc = o(n ^ n), sc = o(n ^ n)
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int ans = INT_MAX;

        vector<vector<int>> dp(n, vector<int>(n, 1e6));

        for(int j = 0; j< n; j++){
            dp[0][j] = matrix[0][j];
        }

        for(int i = 1; i< n; i++){
            for(int j = 0; j< n; j++){
                int stright = matrix[i][j] + dp[i-1][j];
                int left = 1e6;
                int right = 1e6;

                if(j-1 >= 0){
                    left = matrix[i][j] + dp[i-1][j-1];
                }

                if(j + 1 < n){
                    right = matrix[i][j] + dp[i-1][j+1];
                }

                dp[i][j] = min(stright, min(left, right));
            }
        }

        int minVal = dp[n-1][0];
        for(int i = 1; i< n; i++){
            minVal = min(minVal, dp[n-1][i]);
        }

        return minVal;
    }
};

// more space optimization: tc = o(n ^ n), sc = o(n)
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int ans = INT_MAX;

        vector<int> prev(n, 1e6);

        for(int j = 0; j< n; j++){
            prev[j] = matrix[0][j];
        }

        for(int i = 1; i< n; i++){
            vector<int> temp(n, 1e6);
            for(int j = 0; j< n; j++){
                int stright = matrix[i][j] + prev[j];
                int left = 1e6;
                int right = 1e6;

                if(j-1 >= 0){
                    left = matrix[i][j] + prev[j-1];
                }

                if(j + 1 < n){
                    right = matrix[i][j] + prev[j+1];
                }

                temp[j] = min(stright, min(left, right));
            }
            prev = temp;
        }

        int minVal = prev[0];
        for(int i = 1; i< n; i++){
            minVal = min(minVal, prev[i]);
        }

        return minVal;
    }
};