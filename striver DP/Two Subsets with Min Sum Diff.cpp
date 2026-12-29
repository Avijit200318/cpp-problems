// Two Subsets with Min Sum Diff (GFG)

// Given an array arr[] containing non-negative integers, divide it into two sets set1 and set2 such that the absolute difference between their sums is minimum and find the minimum difference.

// Note: One of the sets may be empty (its sum is then 0).

// Examples:

// Input: arr[] = [1, 6, 11, 5]
// Output: 1
// Explanation: 
// Subset1 = [1, 5, 6], sum of Subset1 = 12 
// Subset2 = [11], sum of Subset2 = 11 
// Hence, minimum difference is 1.  
// Input: arr[] = [1, 4]
// Output: 3
// Explanation: 
// Subset1 = [1], sum of Subset1 = 1
// Subset2 = [4], sum of Subset2 = 4
// Hence, minimum difference is 3.
// Input: arr[] = [1]
// Output: 1
// Explanation: 
// Subset1 = [1], sum of Subset1 = 1
// Subset2 = [], sum of Subset2 = 0
// Hence, minimum difference is 1.


// **tabulaton method**
class Solution {
  public:
    int minDifference(vector<int>& arr) {
        int n = arr.size();
        int sum = 0;
        
        for(int i = 0; i< n; i++){
            sum += arr[i];
        }
        
        // create the tabulation table for target = sum
        
        vector<vector<bool>> dp(n, vector<bool>(sum+1, false));
        
        for(int i = 0; i< n; i++){
            dp[i][0] = true;
        }
        
        if(arr[0] <= sum) dp[0][arr[0]] = true;
        // handle the overflow case
        
        for(int i = 1; i< n; i++){
            for(int target = 1; target <= sum; target++){
                bool notPick = dp[i-1][target];
                bool pick = false;
                
                if(target >= arr[i]){
                    pick = dp[i-1][target-arr[i]];
                }
                
                dp[i][target] = pick || notPick;
            }
        }
        
        
        // we careated the dp table
        int minVal = INT_MAX;
        
        for(int i = 0; i<= sum / 2; i++){
            if(dp[n-1][i]){
                int s1 = i;
                int s2 = sum - s1;
                
                minVal = min(minVal, abs(s1 - s2));
            }
        }
        
        return minVal;
    }
};
