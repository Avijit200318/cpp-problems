// // Domino and Tromino Tiling

// You have two types of tiles: a 2 x 1 domino shape and a tromino shape. You may rotate these shapes.


// Given an integer n, return the number of ways to tile an 2 x n board. Since the answer may be very large, return it modulo 109 + 7.

// In a tiling, every square must be covered by a tile. Two tilings are different if and only if there are two 4-directionally adjacent cells on the board such that exactly one of the tilings has both squares occupied by a tile.

 

// Example 1:


// Input: n = 3
// Output: 5
// Explanation: The five different ways are shown above.


class Solution {
public:
    int helper(int r1, int r2){
        int mod = 1e9+7;
        if(r1 == -1 && r2 == -1) return 1;
        if(r1 <= -1 || r2 <= -1) return 0;

        long long cnt = 0;
        if(r1 == r2){
            cnt += helper(r1-2, r2-2);
            cnt += helper(r1-1, r2-1);
            cnt += helper(r1-2, r2-1);
            cnt += helper(r1-1, r2-2);
        }
        else if(r1 > r2){
            cnt += helper(r1-2, r2);
            cnt += helper(r1-2, r2-1);
        }
        else{
            cnt += helper(r1, r2-2);
            cnt += helper(r1-1, r2-2);
        }

        return cnt % mod;
    }

    int numTilings(int n) {
        int r1 = n-1, r2 = n-1;
        return helper(r1, r2);
    }
};


// memorization: TC = o(n^2), SC = o(n ^ 2) + o(2n)
class Solution {
public:
    int helper(int r1, int r2, vector<vector<int>>& dp){
        int mod = 1e9+7;
        if(r1 == -1 && r2 == -1) return 1;
        if(r1 <= -1 || r2 <= -1) return 0;

        if(dp[r1][r2] != -1) return dp[r1][r2];

        long long cnt = 0;
        if(r1 == r2){
            cnt += helper(r1-2, r2-2, dp);
            cnt += helper(r1-1, r2-1, dp);
            cnt += helper(r1-2, r2-1, dp);
            cnt += helper(r1-1, r2-2, dp);
        }
        else if(r1 > r2){
            cnt += helper(r1-2, r2, dp);
            cnt += helper(r1-2, r2-1, dp);
        }
        else{
            cnt += helper(r1, r2-2, dp);
            cnt += helper(r1-1, r2-2, dp);
        }

        dp[r1][r2] = cnt % mod;
        return cnt % mod;
    }

    int numTilings(int n) {
        int r1 = n-1, r2 = n-1;
        vector<vector<int>> dp(n, vector<int>(n, -1));

        return helper(r1, r2, dp);
    }
};


// Tabulization: TC = o(n ^ 2), sc = o(n ^ 2)

class Solution {
public:
    int numTilings(int n) {
        int r1 = n-1, r2 = n-1;

        // in memorization we return 1 when the r1 = -1 and r2 = -1
        // since the value we get when it reaches -1, -1 instead of 0, 0. we have to use 1 extra space
        // to represent the base case, so the dp array size for tabulation became (n+1) x (n+1)
        // and the final answer will be in (n, n) position
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        dp[0][0] = 1;
        int mod = 1e9 + 7;

        for(int i = 0; i<= n; i++){
            for(int j = 0; j<= n; j++){
                if(i == 0 && j == 0) continue;

                long long cnt = 0;
                if(i == j){
                    if(i - 1 >= 0 && j - 1 >= 0){
                        cnt += dp[i-1][j-1];
                    }

                    if(i - 2 >= 0 && j - 2 >= 0){
                        cnt += dp[i-2][j-2];
                    }

                    if(i - 1 >= 0 && j - 2 >= 0){
                        cnt += dp[i-1][j-2];
                    }

                    if(i - 2 >= 0 && j - 1 >= 0){
                        cnt += dp[i-2][j-1];
                    }
                }
                else if(i > j){
                    if(i - 2 >= 0){
                        cnt += dp[i-2][j];

                        if(j - 1 >= 0){
                            cnt += dp[i-2][j-1];
                        }
                    }
                }
                else{
                    if(j - 2 >= 0){
                        cnt += dp[i][j-2];

                        if(i - 1 >= 0){
                            cnt += dp[i-1][j-2];
                        }
                    }
                }
                dp[i][j] = cnt % mod;
            }
        }
        return dp[n][n];
    }
};
