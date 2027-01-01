// Target Sum

// You are given an integer array nums and an integer target.

// You want to build an expression out of nums by adding one of the symbols '+' and '-' before each integer in nums and then concatenate all the integers.

// For example, if nums = [2, 1], you can add a '+' before 2 and a '-' before 1 and concatenate them to build the expression "+2-1".
// Return the number of different expressions that you can build, which evaluates to target.

 

// Example 1:

// Input: nums = [1,1,1,1,1], target = 3
// Output: 5
// Explanation: There are 5 ways to assign symbols to make the sum of nums be target 3.
// -1 + 1 + 1 + 1 + 1 = 3
// +1 - 1 + 1 + 1 + 1 = 3
// +1 + 1 - 1 + 1 + 1 = 3
// +1 + 1 + 1 - 1 + 1 = 3
// +1 + 1 + 1 + 1 - 1 = 3
// Example 2:

// Input: nums = [1], target = 1
// Output: 1
 

// Constraints:

// 1 <= nums.length <= 20
// 0 <= nums[i] <= 1000
// 0 <= sum(nums[i]) <= 1000
// -1000 <= target <= 1000


// **** this problem we can solve like find subsets where s1 - s2 = d***
// **'+' assign means that is one subset and '-' means that is other subset and the difference will be the target

class Solution {
public:
    int helper(int idx, vector<int>& nums, int target){
        if(idx == 0){
            if(target == 0 && nums[0] == 0) return 2;
            if(target == 0 || nums[0] == target) return 1;
            return 0;
        }


        int notPick = helper(idx-1, nums, target);
        int pick = 0;

        if(target >= nums[idx]){
            pick = helper(idx-1, nums, target-nums[idx]);
        }

        return pick + notPick;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int sum = 0;

        for(int i = 0; i< n; i++){
            sum += nums[i];
        }

        if(sum - target < 0 || (sum - target) % 2 == 1) return 0;


        return helper(n-1, nums, (sum - target)/2);
    }
};

// memorization:
class Solution {
public:
    int helper(int idx, vector<int>& nums, int target, vector<vector<int>>& dp){
        if(idx == 0){
            if(target == 0 && nums[0] == 0) return 2;
            if(target == 0 || nums[0] == target) return 1;
            return 0;
        }

        if(dp[idx][target] != -1) return dp[idx][target];

        int notPick = helper(idx-1, nums, target, dp);
        int pick = 0;

        if(target >= nums[idx]){
            pick = helper(idx-1, nums, target-nums[idx], dp);
        }

        dp[idx][target] = pick + notPick;
        return pick + notPick;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int sum = 0;

        for(int i = 0; i< n; i++){
            sum += nums[i];
        }

        if(sum - target < 0 || (sum - target) % 2 == 1) return 0;

        // dp
        vector<vector<int>> dp(n, vector<int>(((sum - target)/2)+1, -1));

        return helper(n-1, nums, (sum - target)/2, dp);
    }
};

// tabulation
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int sum = 0;

        for(int i = 0; i< n; i++){
            sum += nums[i];
        }

        if(sum - target < 0 || (sum - target) % 2 == 1) return 0;

        // dp
        int actualTarget = (sum - target) / 2;
        vector<vector<int>> dp(n, vector<int>(actualTarget+1, 0));

        // base conditions

        if(nums[0] == 0) dp[0][0] = 2;
        else dp[0][0] = 1;

        if(nums[0] != 0 && nums[0] <= actualTarget) dp[0][nums[0]] = 1;

        for(int i = 1; i< n; i++){
            for(int target = 0; target<= actualTarget; target++){
                int notPick = dp[i-1][target];
                int pick = 0;

                if(target >= nums[i]){
                    pick = dp[i-1][target - nums[i]];
                }

                dp[i][target] = pick + notPick;
            }
        }

        return dp[n-1][actualTarget];
    }
};


// space optimization
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int sum = 0;

        for(int i = 0; i< n; i++){
            sum += nums[i];
        }

        if(sum - target < 0 || (sum - target) % 2 == 1) return 0;

        // dp
        int actualTarget = (sum - target) / 2;
        vector<int> prev(actualTarget+1, 0);
        vector<int> current(actualTarget+1, 0);

        // base conditions

        if(nums[0] == 0) prev[0] = 2;
        else prev[0] = 1;

        if(nums[0] != 0 && nums[0] <= actualTarget) prev[nums[0]] = 1;

        for(int i = 1; i< n; i++){
            for(int target = 0; target<= actualTarget; target++){
                int notPick = prev[target];
                int pick = 0;

                if(target >= nums[i]){
                    pick = prev[target - nums[i]];
                }

                current[target] = pick + notPick;
            }

            prev = current;
        }

        return prev[actualTarget];
    }
};