// Maximum sum of non-adjacent elements

// You are given an array/list of ‘N’ integers. You are supposed to return the maximum sum of the subsequence with the constraint that no two
// elements are adjacent in the given array/list.

// Sample Input 1:
// 2
// 3
// 1 2 4
// 4
// 2 1 4 9
// Sample Output 1:
// 5
// 11

#include <bits/stdc++.h> 

int helper(int idx, vector<int>& nums){
    if(idx == 0) return nums[idx];
    if(idx < 0) return 0;

    int pick = nums[idx] + helper(idx-2, nums);
    int notPick = helper(idx-1, nums);

    return max(pick, notPick);
}

int maximumNonAdjacentSum(vector<int> &nums){
    int n = nums.size();

    return helper(n-1, nums);
}


// Memorization: TC = o(n), SC = o(n) + o(n)
#include <bits/stdc++.h> 

int helper(int idx, vector<int>& nums, vector<int>& dp){
    if(idx == 0) return nums[idx];
    if(idx < 0) return 0;
    if(dp[idx] != -1) return dp[idx];


    int pick = nums[idx] + helper(idx-2, nums, dp);
    int notPick = helper(idx-1, nums, dp);

    dp[idx] = max(pick, notPick);
    return dp[idx];
}

int maximumNonAdjacentSum(vector<int> &nums){
    int n = nums.size();
    vector<int> dp(n, -1);

    return helper(n-1, nums, dp);
}



// Tabulization: TC = o(n), SC = o(n)

#include <bits/stdc++.h> 

int maximumNonAdjacentSum(vector<int> &nums){
    int n = nums.size();
    vector<int> dp(n);
    dp[0] = nums[0];

    for(int i = 1; i< n; i++){
        int pick = nums[i];
        if(i - 2 >= 0){
            pick += dp[i-2];
        }

        int notPick = dp[i-1];

        dp[i] = max(pick, notPick);
    }

    return dp[n-1];
}



// more optimize solutions: TC: O(n), SC: O(1)
#include <bits/stdc++.h> 

int maximumNonAdjacentSum(vector<int> &nums){
    int n = nums.size();
    int prev = nums[0];
    int prev2 = 0;

    for(int i = 1; i< n; i++){
        int pick = nums[i] + prev2;

        int notPick = prev;

        int current = max(pick, notPick);

        prev2 = prev;
        prev = current;
    }

    return prev;
}