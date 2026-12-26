// Minimal Cost of Jumps

// You are given an array arr[] of height of n stones and an integer k, where arr[i] represents the height of the i-th stone. You start at index 0 and want to reach the last stone (index n-1). From any index i, you can jump to any index j such that i < j ≤ i+k. The cost of jumping from stone i to stone j is abs(arr[i] − arr[j]). Find the minimum total cost required to reach the last stone.

// Examples:

// Input: k = 3, arr[] = [10, 30, 40, 50, 20]
// Output: 30
// Explanation: An optimal path is from index 0->1->4. The minimum possible total cost is calculated as |10−30| + |30−20| = 20+10 = 30.
// Input: k = 1, arr[] = [10, 20, 10]
// Output: 20
// Explanation: An optimal path is from index 0->1->2. The minimum possible total cost is calculated as |10−20| + |20−10| = 10+10 = 20.


class Solution {
  public:
    int helper(int idx, vector<int>& arr, int k){
        if(idx == 0) return 0;
        
        int minVal = INT_MAX;
        for(int i = 1; i<= k; i++){
            if(idx - i >= 0){
                int jump = abs(arr[idx] - arr[idx-i]) + helper(idx-i, arr, k);
                minVal = min(minVal, jump);
            }
        }
        
        return minVal;
    }
    
    int minimizeCost(int k, vector<int>& arr) {
        int n = arr.size();
        
        return helper(n-1, arr, k);
    }
};


// DP memorization: TC: o(n * k), SC = o(n) + o(n)

class Solution {
  public:
    int helper(int idx, vector<int>& arr, int k, vector<int>& dp){
        if(idx == 0) return 0;
        if(dp[idx] != -1) return dp[idx];
        
        int minVal = INT_MAX;
        for(int i = 1; i<= k; i++){
            if(idx - i >= 0){
                int jump = abs(arr[idx] - arr[idx-i]) + helper(idx-i, arr, k, dp);
                minVal = min(minVal, jump);
            }
        }
        
        dp[idx] = minVal;
        return dp[idx];
    }
    
    int minimizeCost(int k, vector<int>& arr) {
        int n = arr.size();
        vector<int> dp(n, -1);
        
        return helper(n-1, arr, k, dp);
    }
};

// Tabulization method: TC = o(n * k), SC = o(n)
class Solution {
  public:
    int minimizeCost(int k, vector<int>& arr) {
        int n = arr.size();
        vector<int> dp(n, -1);
        dp[0] = 0;
        
        for(int i = 1; i< n; i++){
            int minVal = INT_MAX;
            
            for(int j = 1; j<= k; j++){
                if(i - j >= 0){
                    int jump = abs(arr[i] - arr[i-j]) + dp[i - j];
                    minVal = min(minVal, jump);
                }
                else{
                    break;
                }
            }
            
            dp[i] = minVal;
        }
        return dp[n-1];
    }
};