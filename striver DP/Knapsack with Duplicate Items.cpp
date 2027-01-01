// Knapsack with Duplicate Items

// Given a set of item whose weights and values are represented by wt[] and val[] respectively. Also given a knapsack with a weight limit capacity. The task is to fill the knapsack in such a way that we get the maximum profit. 

// Note:  Each item can be taken any number of times.

// Examples:

// Input: val[] = [1, 1], wt[] = [2, 1], capacity = 3
// Output: 3
// Explanation: The optimal choice is to pick the 2nd element 3 times.
// Input: val[] = [10, 40, 50, 70], wt[] = [1, 3, 4, 5], capacity = 8
// Output: 110
// Explanation: The optimal choice is to pick the 2nd element and the 4th element.
// Input: val[] = [6, 8, 7, 100], wt[] = [2, 3, 4, 5], capacity = 1
// Output: 0
// Explanation: We can't pick any element. Hence, total profit is 0.
// Constraints:

// 1 ≤ capacity, val.size() ≤ 1000
// 1 ≤ val[i], wt[i] ≤ 100
// wt.size() ≤ 1000
// wt.size() = val.size()


class Solution {
  public:
    int helper(int idx, vector<int>& val, vector<int>& wt, int capacity){
        if(capacity == 0) return 0;
        if(idx == 0){
            return (capacity / wt[0]) * val[0];
        }
        
        int notPick = helper(idx-1, val, wt, capacity);
        int pick = INT_MIN;
        
        if(capacity >= wt[idx]){
            pick = val[idx] + helper(idx, val, wt, capacity-wt[idx]);
        }
        
        return max(pick, notPick);
    }
  
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = val.size();
        
        return helper(n-1, val, wt, capacity);
    }
};

// tc = exponential, sc = o(target)

// memorization: tc = o(n * target), sc = o(n * target) + o(target)
class Solution {
  public:
    int helper(int idx, vector<int>& val, vector<int>& wt, int capacity, vector<vector<int>>& dp){
        if(capacity == 0) return 0;
        if(idx == 0){
            return (capacity / wt[0]) * val[0];
        }
        
        if(dp[idx][capacity] != -1) return dp[idx][capacity];
        
        int notPick = helper(idx-1, val, wt, capacity, dp);
        int pick = INT_MIN;
        
        if(capacity >= wt[idx]){
            pick = val[idx] + helper(idx, val, wt, capacity-wt[idx], dp);
        }
        
        dp[idx][capacity] = max(pick, notPick);
        return max(pick, notPick);
    }
  
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = val.size();
        vector<vector<int>> dp(n, vector<int>(capacity+1, -1));
        
        return helper(n-1, val, wt, capacity, dp);
    }
};

// Tabulation: tc = o(n * target), sc = o(n * target)
class Solution {
  public:
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = val.size();
        vector<vector<int>> dp(n, vector<int>(capacity+1, 0));
        
        for(int weight = 1; weight <= capacity; weight++){
            dp[0][weight] = (weight / wt[0]) * val[0];
        }
        
        
        for(int i = 1; i< n; i++){
            for(int weight = 1; weight <= capacity; weight++){
                int notPick = dp[i-1][weight];
                int pick = INT_MIN;
                
                if(weight >= wt[i]){
                    pick = val[i] + dp[i][weight-wt[i]];
                }
                
                dp[i][weight] = max(pick, notPick);
            }
        }
        
        return dp[n-1][capacity];
    }
};

// more spaceoptimization: o(n)
class Solution {
  public:
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = val.size();
        vector<int> prev(capacity+1, 0);
        vector<int> current(capacity+1, 0);
        
        for(int weight = 1; weight <= capacity; weight++){
            prev[weight] = (weight / wt[0]) * val[0];
        }
        
        
        for(int i = 1; i< n; i++){
            for(int weight = 1; weight <= capacity; weight++){
                int notPick = prev[weight];
                int pick = INT_MIN;
                
                if(weight >= wt[i]){
                    pick = val[i] + current[weight-wt[i]];
                }
                
                current[weight] = max(pick, notPick);
            }
            prev = current;
        }
        
        return prev[capacity];
    }
};