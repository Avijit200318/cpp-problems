// Coin Change II

// You are given an integer array coins representing coins of different denominations and an integer amount representing a total amount of money.

// Return the number of combinations that make up that amount. If that amount of money cannot be made up by any combination of the coins, return 0.

// You may assume that you have an infinite number of each kind of coin.

// The final answer is guaranteed to fit into a signed 32-bit integer.

 

// Example 1:

// Input: amount = 5, coins = [1,2,5]
// Output: 4
// Explanation: there are four ways to make up the amount:
// 5=5
// 5=2+2+1
// 5=2+1+1+1
// 5=1+1+1+1+1
// Example 2:

// Input: amount = 3, coins = [2]
// Output: 0
// Explanation: the amount of 3 cannot be made up just with coins of 2.
// Example 3:

// Input: amount = 10, coins = [10]
// Output: 1


class Solution {
public:
    int helper(int idx, vector<int>& coins, int target){
        if(target == 0) return 1;
        if(idx == 0){
            return target % coins[0] == 0;
        }

        int notPick = helper(idx-1, coins, target);
        int pick = 0;

        if(target >= coins[idx]){
            pick = helper(idx, coins, target-coins[idx]);
        }

        return pick + notPick;
    }

    int change(int amount, vector<int>& coins) {
        int n = coins.size();

        return helper(n-1, coins, amount);
    }
};

// tc = exponential, sc = o(target) [worst case]

// memorization: tc = o(n * target), sc = o(target) + o(n * target)

class Solution {
public:
    int helper(int idx, vector<int>& coins, int target, vector<vector<int>>& dp){
        if(target == 0) return 1;
        if(idx == 0){
            return target % coins[0] == 0;
        }

        if(dp[idx][target] != -1) return dp[idx][target];

        int notPick = helper(idx-1, coins, target, dp);
        int pick = 0;

        if(target >= coins[idx]){
            pick = helper(idx, coins, target-coins[idx], dp);
        }

        dp[idx][target] = pick + notPick;
        return pick + notPick;
    }

    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount+1, -1));

        return helper(n-1, coins, amount, dp);
    }
};

// Tabulation: tc = o(n * target), sc = o(n * target)
class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        // vector<vector<int>> dp(n, vector<int>(amount+1, 0));
        // some test cases are not computed because of int overflow
        vector<vector<unsigned long long>> dp(n, vector<unsigned long long>(amount+1, 0));

        // base condtion
        for(int i = 0; i< n; i++){
            dp[i][0] = 1;
        }

        for(int target = 1; target <= amount; target++){
            dp[0][target] = target % coins[0] == 0? 1 : 0;
        }


        for(int i = 1; i< n; i++){
            for(int target = 1; target <= amount; target++){
                unsigned long long notPick = dp[i-1][target];
                unsigned long long pick = 0;

                if(target >= coins[i]){
                    pick = dp[i][target - coins[i]];
                }

                dp[i][target] = pick + notPick;
            }
        }

        return int(dp[n-1][amount]);
    }
};


// more space optimization: sc = o(target)
class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        // vector<vector<int>> dp(n, vector<int>(amount+1, 0));
        // some test cases are not computed because of int overflow
        vector<unsigned long long> prev(amount+1, 0);
        vector<unsigned long long> current(amount+1, 0);
        current[0] = 1;
        // we have to add this because int this function we have to use the current for pick conditon
        // current[0] means the target is 0 and that is one of the condition that we marked for prev but not current first

        // base condtion
        
        // for(int i = 0; i< n; i++){
            prev[0] = 1;
        // }

        for(int target = 1; target <= amount; target++){
            prev[target] = target % coins[0] == 0? 1 : 0;
        }


        for(int i = 1; i< n; i++){
            for(int target = 1; target <= amount; target++){
                unsigned long long notPick = prev[target];
                unsigned long long pick = 0;

                if(target >= coins[i]){
                    pick = current[target - coins[i]];
                }

                current[target] = pick + notPick;
            }
            prev = current;
        }

        return int(prev[amount]);
    }
};