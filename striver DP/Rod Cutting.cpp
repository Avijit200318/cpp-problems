// Rod Cutting

// Given a rod of length n inches and an array price[], where price[i] denotes the value of a piece of length i (1-based Index). Determine the maximum value obtainable by cutting up the rod and selling the pieces.

// Note: The value of n is equal to the size of price array.

// Example:

// Input: price[] = [1, 5, 8, 9, 10, 17, 17, 20]
// Output: 22
// Explanation: The maximum obtainable value is 22 by cutting in two pieces of lengths 2 and 6, i.e., 5 + 17 = 22.
// Input: price[] = [3, 5, 8, 9, 10, 17, 17, 20]
// Output: 24
// Explanation: The maximum obtainable value is 24 by cutting the rod into 8 pieces of length 1, i.e, 8*price[1] = 8*3 = 24.
// Input: price[] = [3]
// Output: 3
// Explanation: There is only 1 way to pick a piece of length 1.

class Solution {
  public:
    int helper(int idx, vector<int>& price, int totalLength){
        if(totalLength == 0) return 0;
        if(idx == 0) return totalLength * price[0];
        
        int rodLength = idx + 1;
        int notPick = helper(idx-1, price, totalLength);
        int pick = INT_MIN;
        
        if(totalLength >= rodLength){
            pick = price[idx] + helper(idx, price, totalLength - rodLength);
        }
        
        return max(pick, notPick);
    }
    
    int cutRod(vector<int> &price) {
        int n = price.size();
        
        return helper(n-1, price, n);
        // (idx, price, road length)
    }
};

// tc = exponential, sc = o(N)

// memorization: tc = o(N * N), sc = o(N) + o(N * N)
class Solution {
  public:
    int helper(int idx, vector<int>& price, int totalLength, vector<vector<int>>& dp){
        if(totalLength == 0) return 0;
        if(idx == 0) return totalLength * price[0];
        
        if(dp[idx][totalLength] != -1) return dp[idx][totalLength];
        
        int rodLength = idx + 1;
        int notPick = helper(idx-1, price, totalLength, dp);
        int pick = INT_MIN;
        
        if(totalLength >= rodLength){
            pick = price[idx] + helper(idx, price, totalLength - rodLength, dp);
        }
        
        dp[idx][totalLength] = max(pick, notPick);
        return max(pick, notPick);
    }
    
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<vector<int>> dp(n, vector<int>(n+1, -1));
        
        return helper(n-1, price, n, dp);
        // (idx, price, road length)
    }
};

// Tabulation: tc = o(n * n), sc = o(n * n)
class Solution {
  public:
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<vector<int>> dp(n, vector<int>(n+1, 0));
        
        for(int length = 1; length <= n; length++){
            dp[0][length] = length * price[0];
        }
        
        for(int i = 1; i < n; i++){
            for(int length = 1; length<= n; length++){
                int rodLength = i+1;
                
                int notPick = dp[i-1][length];
                int pick = INT_MIN;
                
                if(length >= rodLength){
                    pick = price[i] + dp[i][length-rodLength];
                }
                
                dp[i][length] = max(pick, notPick);
            }
        }
        
        return dp[n-1][n];
    }
};


// space optimization: tc = o(n * n), sc = o(n)
class Solution {
  public:
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<int> prev(n+1, 0);
        vector<int> current(n+1, 0);
        
        for(int length = 1; length <= n; length++){
            prev[length] = length * price[0];
        }
        
        for(int i = 1; i < n; i++){
            for(int length = 1; length<= n; length++){
                int rodLength = i+1;
                
                int notPick = prev[length];
                int pick = INT_MIN;
                
                if(length >= rodLength){
                    pick = price[i] + current[length-rodLength];
                }
                
                current[length] = max(pick, notPick);
            }
            prev = current;
        }
        
        return prev[n];
    }
};