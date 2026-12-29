// Subset Sum Equals to Target

// Sample Input 1:
// 2
// 4 5
// 4 3 2 1
// 5 4
// 2 5 1 6 7
// Sample Output 1:
// true
// false


class Solution {
  public:
    bool helper(int idx, int target, vector<int>& arr){
        if(target == 0) return true;
        if(idx == 0) return arr[0] == target;
        
        int notPick = helper(idx-1, target, arr);
        int pick = false;
        
        if(target >= arr[idx]){
            pick = helper(idx-1, target - arr[idx], arr);
        }
        
        return pick || notPick;
    }
    
    bool isSubsetSum(vector<int>& arr, int sum) {
        int n = arr.size();
        
        return helper(n-1, sum, arr);
    }
};

// TC = o(2^n), SC = o(n)

// memorization: TC = o(n^2), SC = o(n) + o(n ^ 2)
class Solution {
  public:
    bool helper(int idx, int target, vector<int>& arr, vector<vector<int>>& dp){
        if(target == 0) return true;
        if(idx == 0) return arr[0] == target;
        if(dp[idx][target] != -1) return dp[idx][target];
        
        int notPick = helper(idx-1, target, arr, dp);
        int pick = false;
        
        if(target >= arr[idx]){
            pick = helper(idx-1, target - arr[idx], arr, dp);
        }
        
        dp[idx][target] = pick || notPick;
        return dp[idx][target];
    }
    
    bool isSubsetSum(vector<int>& arr, int sum) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(sum+1, -1));
        
        return helper(n-1, sum, arr, dp);
    }
};

// Tabulation: TC = o(n ^ 2), SC = o(n ^ 2)

class Solution {
  public:
    bool isSubsetSum(vector<int>& arr, int sum) {
        int n = arr.size();
        vector<vector<bool>> dp(n, vector<bool>(sum+1, false));
        
        for(int i = 0; i< n; i++){
            dp[i][0] = true;
        }
        
        dp[0][arr[0]] = true;
        
        
        for(int i = 1; i< n; i++){
            for(int target = 1; target <= sum; target++){
                int notPick = dp[i-1][target];
                int pick = false;
                
                if(target >= arr[i]){
                    pick = dp[i-1][target-arr[i]];
                }
                
                dp[i][target] = pick || notPick;
            }
        }
        
        return dp[n-1][sum];
    }
};

// space optimization: sc = o(n)
class Solution {
  public:
    bool isSubsetSum(vector<int>& arr, int sum) {
        int n = arr.size();
        vector<bool> prev(sum+1, false);
        vector<bool> current(sum+1, false);
        
        // this is true for every row. because the first position is when the target is always 0
        prev[0] = true;
        current[0] = true;
        
        // we don't need these lines anymore that is handled in this top two line
        // for(int i = 0; i< n; i++){
        //     dp[i][0] = true;
        // }
        
        prev[arr[0]] = true;
        
        
        for(int i = 1; i< n; i++){
            for(int target = 1; target <= sum; target++){
                int notPick = prev[target];
                int pick = false;
                
                if(target >= arr[i]){
                    pick = prev[target-arr[i]];
                }
                
                current[target] = pick || notPick;
            }
            prev = current;
        }
        
        return prev[sum];
    }
};
