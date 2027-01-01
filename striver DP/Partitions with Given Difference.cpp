// Partitions with Given Difference


// Given an array arr[] and an integer diff, count the number of ways to partition the array into two subsets such that the difference between their sums is equal to diff.

// Note: A partition in the array means dividing an array into two subsets say S1 and S2 such that the union of S1 and S2 is equal to the original array and each element is present in only one of the subsets.

// Examples :

// Input: arr[] = [5, 2, 6, 4], diff = 3
// Output: 1
// Explanation: There is only one possible partition of this array. Partition : [6, 4], [5, 2]. The subset difference between subset sum is: (6 + 4) - (5 + 2) = 3.
// Input: arr[] = [1, 1, 1, 1], diff = 0 
// Output: 6 
// Explanation: We can choose two 1's from indices [0,1], [0,2], [0,3], [1,2], [1,3], [2,3] and put them in sum1 and remaining two 1's in sum2.
// Thus there are total 6 ways for partition the array arr. 
// Input: arr[] = [3, 2, 5, 1], diff = 4  
// Output: 0
// Explanation: There is no possible partition of the array that satisfy the given difference. 


class Solution {
  public:
    int helper(int idx, vector<int>& arr, int target){
        if(idx == 0){
            if(target == 0 && arr[0] == 0) return 2;
            if(target == 0 ||  arr[0] == target) return 1;
            return 0;
        }
        
        int notPick = helper(idx-1, arr, target);
        int pick = 0;
        
        if(target >= arr[idx]){
            pick = helper(idx-1, arr, target-arr[idx]);
        }
        
        return pick + notPick;
    }
    
    int countPartitions(vector<int>& arr, int diff) {
        int n = arr.size();
        int sum = 0;
        
        for(int i = 0; i< n; i++){
            sum += arr[i];
        }
        
        int target = sum - diff;
        
        if(target < 0 || target % 2 == 1) return 0;
        
        
        // count subset with sum equal to target
        return helper(n-1, arr, target/2);
    }
};

// TC = o(n) + o(2 ^ n), sc = o(n)

// memoriztion: TC = o(n) + o(n ^ 2), sc = o(n) + o(n^2)
class Solution {
  public:
    int helper(int idx, vector<int>& arr, int target, vector<vector<int>>& dp){
        if(idx == 0){
            if(target == 0 && arr[0] == 0) return 2;
            if(target == 0 ||  arr[0] == target) return 1;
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
    
    int countPartitions(vector<int>& arr, int diff) {
        int n = arr.size();
        int sum = 0;
        
        for(int i = 0; i< n; i++){
            sum += arr[i];
        }
        
        int target = sum - diff;
        
        if(target < 0 || target % 2 == 1) return 0;
        
        
        // dp
        vector<vector<int>> dp(n, vector<int>((target/2) + 1, -1));
        
        // count subset with sum equal to target
        return helper(n-1, arr, target/2, dp);
    }
};


// tabulization: tc = o(n) + o(n ^ 2), sc = o(n^2)
class Solution {
  public:
    int countPartitions(vector<int>& arr, int diff) {
        int n = arr.size();
        int sum = 0;
        
        for(int i = 0; i< n; i++){
            sum += arr[i];
        }
        
        int target = sum - diff;
        
        if(target < 0 || target % 2 == 1) return 0;
        
        
        // tabulation
        vector<vector<int>> dp(n, vector<int>((target/2) + 1, 0));
        
        if(arr[0] == 0){
            dp[0][0] = 2;
            // when the target and first element is 0
        }
        else{
            dp[0][0] = 1;
            // only the target is 0
        }
        
        if(arr[0] != 0 && arr[0] <= target / 2) dp[0][arr[0]] = 1;
        // if arr[0] == 0 then it rewrite the condition when the count will be 2
        
        for(int i = 1; i< n; i++){
            for(int t = 0; t <= target/2; t++){
                int notPick = dp[i-1][t];
                int pick = 0;
                
                if(t >= arr[i]){
                    pick = dp[i-1][t - arr[i]];
                }
                
                dp[i][t] = pick + notPick;
            }
        }
        
        return dp[n-1][(target/2)];
    }
};

// more space optimization: tc = o(n) + o(n ^ 2), sc = o(n)
class Solution {
  public:
    int countPartitions(vector<int>& arr, int diff) {
        int n = arr.size();
        int sum = 0;
        
        for(int i = 0; i< n; i++){
            sum += arr[i];
        }
        
        int target = sum - diff;
        
        if(target < 0 || target % 2 == 1) return 0;
        
        
        // tabulation
        vector<int> prev((target/2) + 1, 0);
        
        if(arr[0] == 0){
            prev[0] = 2;
            // when the target and first element is 0
        }
        else{
            prev[0] = 1;
            // only the target is 0
        }
        
        if(arr[0] != 0 && arr[0] <= target / 2) prev[arr[0]] = 1;
        // if arr[0] == 0 then it rewrite the condition when the count will be 2
        
        for(int i = 1; i< n; i++){
            vector<int> current((target/2)+1, 0);
            
            for(int t = 0; t <= target/2; t++){
                int notPick = prev[t];
                int pick = 0;
                
                if(t >= arr[i]){
                    pick = prev[t - arr[i]];
                }
                
                current[t] = pick + notPick;
            }
            prev = current;
        }
        
        return prev[(target/2)];
    }
};