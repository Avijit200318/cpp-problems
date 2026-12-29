// Min Cost Climbing Stairs

// You are given an integer array cost where cost[i] is the cost of ith step on a staircase.

// Once you pay the cost, you can either climb one or two steps.

// You can either start from the step with index 0, or the step with index 1.

// Return the minimum cost to reach the top of the staircase, which is the position just past the last step (index cost.length).

 

// Example 1:

// Input: cost = [10,15,20]
// Output: 15
// Explanation: You will start at index 1.
// - Pay 15 and climb two steps to reach the top.
// The total cost is 15.
// Example 2:

// Input: cost = [1,100,1,1,1,100,1,1,100,1]
// Output: 6
// Explanation: You will start at index 0.
// - Pay 1 and climb two steps to reach index 2.
// - Pay 1 and climb two steps to reach index 4.
// - Pay 1 and climb two steps to reach index 6.
// - Pay 1 and climb one step to reach index 7.
// - Pay 1 and climb two steps to reach index 9.
// - Pay 1 and climb one step to reach the top.
// The total cost is 6.


// *** using memorization***
class Solution {
public:
    int helper(int idx, vector<int>& cost, vector<int>& dp){
        if(idx == -1) return 0;
        if(idx == 0) return cost[0];
        if(dp[idx] != -1) return dp[idx];

        int left = cost[idx] + helper(idx-1, cost, dp);
        int right = INT_MAX;

        if(idx > 0){
            right = cost[idx] + helper(idx-2, cost, dp);
        }

        dp[idx] = min(left, right);
        return min(left, right);
    }

    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();
        vector<int> dp(n, -1);

        int a = helper(n-1, cost, dp);
        dp.resize(n, -1);
        int b = helper(n-2, cost, dp);

        return min(a, b);
    }
};