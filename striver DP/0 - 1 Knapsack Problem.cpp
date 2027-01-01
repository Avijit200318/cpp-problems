// 0 - 1 Knapsack Problem

// Given two arrays, val[] and wt[], where each element represents the value and weight of an item respectively, and an integer W representing the maximum capacity of the knapsack (the total weight it can hold).

// Put the items into the knapsack such that the total value obtained is maximum without exceeding the capacity W.
// You can either include an item completely or exclude it entirely, fractional selection of items is not allowed.
// Each item is available only once.
// Examples :

// Input: W = 4, val[] = [1, 2, 3], wt[] = [4, 5, 1]
// Output: 3
// Explanation: Choose the last item, which weighs 1 unit and has a value of 3.
// Input: W = 3, val[] = [1, 2, 3], wt[] = [4, 5, 6] 
// Output: 0
// Explanation: Every item has a weight exceeding the knapsack's capacity (3)


class Solution {
  public:
    int helper(int idx, vector<int>& val, vector<int>& wt, int weight){
        if(weight == 0) return 0;
        
        if(idx == 0){
            if(weight >= wt[0]) return val[0];
            return 0;
        }
        
        int notPick = helper(idx-1, val, wt, weight);
        int pick = INT_MIN;
        
        if(weight >= wt[idx]){
            pick = val[idx] + helper(idx-1, val, wt, weight - wt[idx]);
        }
        
        return max(pick, notPick);
    }
  
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        
        return helper(n-1, val, wt, W);
    }
};

// tc = o(2 ^ n), sc = o(n)

// memorization: tc = o(n^2), sc = o(n) + o(n^2)
class Solution {
  public:
    int helper(int idx, vector<int>& val, vector<int>& wt, int weight, vector<vector<int>>& dp){
        if(weight == 0) return 0;
        
        if(idx == 0){
            if(weight >= wt[0]) return val[0];
            return 0;
        }
        
        if(dp[idx][weight] != -1) return dp[idx][weight];
        
        int notPick = helper(idx-1, val, wt, weight, dp);
        int pick = INT_MIN;
        
        if(weight >= wt[idx]){
            pick = val[idx] + helper(idx-1, val, wt, weight - wt[idx], dp);
        }
        
        dp[idx][weight] = max(pick, notPick);
        return dp[idx][weight];
    }
  
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<vector<int>> dp(n, vector<int>(W+1, -1));
        
        return helper(n-1, val, wt, W, dp);
    }
};

// Tabulation: tc = o(n^2), sc = o(n^2)
class Solution {
  public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<vector<int>> dp(n, vector<int>(W+1, 0));
        
        // weight = 0 -> 0. we don't need to implement it
        // idx = 0 and wt[0] <= Wegiht then we can take val[0]
        
        for(int w = wt[0]; w <= W; w++){
            dp[0][w] = val[0];
        }
        // end of base condition
        
        
        for(int i = 1; i< n; i++){
            for(int w = 1; w<= W; w++){
                int notPick = dp[i-1][w];
                int pick = INT_MIN;
                
                if(w >= wt[i]){
                    pick = val[i] + dp[i-1][w-wt[i]];
                }
                
                dp[i][w] = max(pick, notPick);
            }
        }
        
        return dp[n-1][W];
    }
};


// space optimization: tc = o(n^2), sc = o(n)
class Solution {
  public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<int> prev(W+1, 0);
        vector<int> current(W+1, 0);
        
        // weight = 0 -> 0. we don't need to implement it
        // idx = 0 and wt[0] <= Wegiht then we can take val[0]
        
        for(int w = wt[0]; w <= W; w++){
            prev[w] = val[0];
        }
        // end of base condition
        
        
        for(int i = 1; i< n; i++){
            for(int w = 1; w<= W; w++){
                int notPick = prev[w];
                int pick = INT_MIN;
                
                if(w >= wt[i]){
                    pick = val[i] + prev[w-wt[i]];
                }
                
                current[w] = max(pick, notPick);
            }
            prev = current;
        }
        
        return prev[W];
    }
};

