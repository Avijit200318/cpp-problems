// Partition Equal Subset Sum

// Given an integer array nums, return true if you can partition the array into two subsets such that the sum of the elements in both subsets is equal or false otherwise.

 

// Example 1:

// Input: nums = [1,5,11,5]
// Output: true
// Explanation: The array can be partitioned as [1, 5, 5] and [11].
// Example 2:

// Input: nums = [1,2,3,5]
// Output: false
// Explanation: The array cannot be partitioned into equal sum subsets.
 

// Constraints:

// 1 <= nums.length <= 200
// 1 <= nums[i] <= 100


class Solution {
public:
    bool helper(int idx, vector<int>& nums, int target){
        if(target == 0) return true;
        if(idx == 0) return nums[0] == target;

        bool notPick = helper(idx-1, nums, target);
        bool pick = false;

        if(target >= nums[idx]){
            pick = helper(idx-1, nums, target - nums[idx]);
        }

        return pick || notPick;
    }

    bool canPartition(vector<int>& nums) {
        int n = nums.size();
        int sum = 0;

        for(int i = 0; i< n; i++){
            sum += nums[i];
        }

        // if the total sum is odd number then we can't split it equal half
        if(sum % 2 == 1) return false;
        
        // we will find a subset of equal total sum / 2. then the remaining number will gave as another sum / 2
        return helper(n-1, nums, sum / 2);
    }
};


// memorization: tc = o(n * target), sc = o(n * target) + o(n)
class Solution {
public:
    bool helper(int idx, vector<int>& nums, int target, vector<vector<int>>& dp){
        if(target == 0) return true;
        if(idx == 0) return nums[0] == target;
        
        if(dp[idx][target] != -1) return dp[idx][target];

        bool notPick = helper(idx-1, nums, target, dp);
        bool pick = false;

        if(target >= nums[idx]){
            pick = helper(idx-1, nums, target - nums[idx], dp);
        }

        dp[idx][target] = pick || notPick;
        return pick || notPick;
    }

    bool canPartition(vector<int>& nums) {
        int n = nums.size();
        int sum = 0;

        for(int i = 0; i< n; i++){
            sum += nums[i];
        }

        // if the total sum is odd number then we can't split it equal half
        if(sum % 2 == 1) return false;
        
        // we will find a subset of equal total sum / 2. then the remaining number will gave as another sum / 2
        vector<vector<int>> dp(n, vector<int>((sum / 2)+1, -1));
        return helper(n-1, nums, sum / 2, dp);
    }
};

// tabulation
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int n = nums.size();
        int sum = 0;

        for(int i = 0; i< n; i++){
            sum += nums[i];
        }

        // if the total sum is odd number then we can't split it equal half
        if(sum % 2 == 1) return false;
        
        // we will find a subset of equal total sum / 2. then the remaining number will gave as another sum / 2
        vector<vector<bool>> dp(n, vector<bool>((sum/2)+1, false));

        for(int i = 0; i< n; i++){
            dp[i][0] = true;
        }

        if(nums[0] <= (sum / 2)) dp[0][nums[0]] = true;
        //*** there is a test case [100, 2, 4] so half = 53 but if we create dp[n-1][53] size
        // then for the 1st value base case dp[0][nums[0]]. nums[0] = 100 out of range error.

        for(int i = 1; i< n; i++){
            for(int target = 1; target <= sum / 2; target++){
                bool notPick = dp[i-1][target];
                bool pick = false;

                if(target >= nums[i]){
                    pick = dp[i-1][target - nums[i]];
                }

                dp[i][target] = pick || notPick;
            }
        }

        return dp[n-1][sum / 2];
    }
};