// Count Subsets with Sum

// Given an array arr[] of non-negative integers and an integer target, count all subsets of the array whose sum is equal to the given target.

// Examples:

// Input: arr[] = [5, 2, 3, 10, 6, 8], target = 10
// Output: 3
// Explanation: The subsets {5, 2, 3}, {2, 8}, and {10} sum up to the target 10.
// Input: arr[] = [2, 5, 1, 4, 3], target = 10
// Output: 3
// Explanation: The subsets {2, 1, 4, 3}, {5, 1, 4}, and {2, 5, 3} sum up to the target 10.
// Input: arr[] = [5, 7, 8], target = 3
// Output: 0
// Explanation: There are no subsets of the array that sum up to the target 3.


class Solution {
  public:
    int helper(int idx, vector<int>& arr, int target){
        // if(target == 0) return 1;
        // if(idx == 0){
        //     return arr[0] == target? 1 : 0;
        // }
        // these two condition fails if the array contain 0. then we have to update the base condition
        
        if(idx == 0){
            if(target == 0 && arr[0] == 0) return 2;
            if(target == 0 || arr[0] == target) return 1;
            return 0;
        }
        
        int notPick = helper(idx-1, arr, target);
        int pick = 0;
        if(target >= arr[idx]){
            pick = helper(idx-1, arr, target-arr[idx]);
        }
        
        return pick + notPick;
    }
  
    int perfectSum(vector<int>& arr, int target) {
        int n = arr.size();
        
        return helper(n-1, arr, target);
    }
};

// tc = o(2^n), sc = o(n)


// memorization: tc = o(n^2), sc = o(n) + o(n^2)
class Solution {
  public:
    int helper(int idx, vector<int>& arr, int target, vector<vector<int>>& dp){
        // if(target == 0) return 1;
        // if(idx == 0){
        //     return arr[0] == target? 1 : 0;
        // }
        // these two condition fails if the array contain 0. then we have to update the base condition
        
        if(idx == 0){
            if(target == 0 && arr[0] == 0) return 2;
            if(target == 0 || arr[0] == target) return 1;
            return 0;
        }
        
        if(dp[idx][target] != -1) return dp[idx][target];
        
        int notPick = helper(idx-1, arr, target, dp);
        int pick = 0;
        if(target >= arr[idx]){
            pick = helper(idx-1, arr, target-arr[idx], dp);
        }
        
        dp[idx][target] = pick + notPick;
        return pick + notPick;
    }
  
    int perfectSum(vector<int>& arr, int target) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(target+1, -1));
        
        return helper(n-1, arr, target, dp);
    }
};

// Tabulation: Tc = o(n ^ 2), sc = o(n ^ 2)
class Solution {
  public:
    int perfectSum(vector<int>& arr, int target) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(target+1, 0));
        
        if(arr[0] == 0){
            dp[0][0] = 2;
            // if the target is 0 and arr[0] == 0 then there is 2 ways
        }
        else{
            dp[0][0] = 1;
            // if only the target is 0
        }
        
        if(arr[0] != 0 && arr[0] <= target) dp[0][arr[0]] = 1;
        // and arr[0] is not 0 otherwise it will overrite the previous count is 2 conditon
        
        for(int i = 1; i< n; i++){
            for(int t = 0; t <= target; t++){
                int notPick = dp[i-1][t];
                int pick = 0;
                
                if(t >= arr[i]){
                    pick = dp[i-1][t-arr[i]];
                }
                
                dp[i][t] = pick + notPick;
            }
        }
        
        return dp[n-1][target];
    }
};

// space optimize
class Solution {
  public:
    int perfectSum(vector<int>& arr, int target) {
        int n = arr.size();
        vector<int> prev(target+1, 0);
        
        if(arr[0] == 0){
            prev[0] = 2;
            // if the target is 0 and arr[0] == 0 then there is 2 ways
        }
        else{
            prev[0] = 1;
            // if only the target is 0
        }
        
        if(arr[0] != 0 && arr[0] <= target) prev[arr[0]] = 1;
        
        for(int i = 1; i< n; i++){
            vector<int> current(target+1, 0);
            
            for(int t = 0; t <= target; t++){
                int notPick = prev[t];
                int pick = 0;
                
                if(t >= arr[i]){
                    pick = prev[t-arr[i]];
                }
                
                current[t] = pick + notPick;
            }
            
            prev = current;
        }
        
        return prev[target];
    }
};