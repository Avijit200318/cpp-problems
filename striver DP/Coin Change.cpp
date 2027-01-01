// Coin Change

// You are given an integer array coins representing coins of different denominations and an integer amount representing a total amount of money.

// Return the fewest number of coins that you need to make up that amount. If that amount of money cannot be made up by any combination of the coins, return -1.

// You may assume that you have an infinite number of each kind of coin.

 

// Example 1:

// Input: coins = [1,2,5], amount = 11
// Output: 3
// Explanation: 11 = 5 + 5 + 1
// Example 2:

// Input: coins = [2], amount = 3
// Output: -1
// Example 3:

// Input: coins = [1], amount = 0
// Output: 0
 

// Constraints:

// 1 <= coins.length <= 12
// 1 <= coins[i] <= 231 - 1
// 0 <= amount <= 104


class Solution {
public:
    int helper(int idx, vector<int>& coins, int target){
        if(target == 0) return 0;
        if(idx == 0){
            if(target % coins[idx] == 0) return target / coins[idx];
            else return 1e9;
            // not possible to create the target using 0 index coin, so return a bigger value because 
            // we want to find the minimum count of coins
        }

        int notPick = helper(idx-1, coins, target);
        int pick = 1e9;

        if(target >= coins[idx]){
            pick = 1 + helper(idx, coins, target - coins[idx]);
        }

        return min(pick, notPick);
    }

    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();

        int a = helper(n-1, coins, amount);

        if(a != 1e9) return a;
        // if a is 1e9 thats means it not possible to create the target using the coins
        return -1;
    }
};

// tc = exponential, sc = o(target)

// memorization: tc = o(n * target), sc = o(n * target) + o(target)
class Solution {
public:
    int helper(int idx, vector<int>& coins, int target, vector<vector<int>>& dp){
        if(target == 0) return 0;
        if(idx == 0){
            if(target % coins[idx] == 0) return target / coins[idx];
            else return 1e9;
            // not possible to create the target using 0 index coin, so return a bigger value because 
            // we want to find the minimum count of coins
        }

        if(dp[idx][target] != -1) return dp[idx][target];

        int notPick = helper(idx-1, coins, target, dp);
        int pick = 1e9;

        if(target >= coins[idx]){
            pick = 1 + helper(idx, coins, target - coins[idx], dp);
        }

        dp[idx][target] =  min(pick, notPick);
        return min(pick, notPick);
    }

    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount+1, -1));

        int a = helper(n-1, coins, amount, dp);

        if(a != 1e9) return a;
        // if a is 1e9 thats means it not possible to create the target using the coins
        return -1;
    }
};


// Tabulation: tc = o(n * target), sc = o(n * target)
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount+1, 0));

        // base condition
        for(int target = 1; target <= amount; target++){
            if(target % coins[0] == 0){
                dp[0][target] = target / coins[0];
            }
            else{
                dp[0][target] = 1e9;
            }
        }


        for(int i = 1; i< n; i++){
            for(int target = 1; target <= amount; target++){
                int notPick = dp[i-1][target];
                int pick = 1e9;

                if(target >= coins[i]){
                    pick = 1 + dp[i][target - coins[i]];
                }

                dp[i][target] = min(pick, notPick);
            }
        }


        if(dp[n-1][amount] != 1e9) return dp[n-1][amount];

        // if a is 1e9 thats means it not possible to create the target using the coins
        return -1;
    }
};

// more space optimization: sc = o(target)
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<int> prev(amount+1, 0);
        vector<int> current(amount+1, 0);

        // base condition
        for(int target = 1; target <= amount; target++){
            if(target % coins[0] == 0){
                prev[target] = target / coins[0];
            }
            else{
                prev[target] = 1e9;
            }
        }


        for(int i = 1; i< n; i++){
            for(int target = 1; target <= amount; target++){
                int notPick = prev[target];
                int pick = 1e9;

                if(target >= coins[i]){
                    pick = 1 + current[target - coins[i]];
                }

                current[target] = min(pick, notPick);
            }

            prev = current;
        }


        if(prev[amount] != 1e9) return prev[amount];

        // if a is 1e9 thats means it not possible to create the target using the coins
        return -1;
    }
};