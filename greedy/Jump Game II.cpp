// Jump Game II

// You are given a 0-indexed array of integers nums of length n. You are initially positioned at index 0.

// Each element nums[i] represents the maximum length of a forward jump from index i. In other words, if you are at index i, you can jump to any index (i + j) where:

// 0 <= j <= nums[i] and
// i + j < n
// Return the minimum number of jumps to reach index n - 1. The test cases are generated such that you can reach index n - 1.

 

// Example 1:

// Input: nums = [2,3,1,1,4]
// Output: 2
// Explanation: The minimum number of jumps to reach the last index is 2. Jump 1 step from index 0 to 1, then 3 steps to the last index.
// Example 2:

// Input: nums = [2,3,0,1,4]
// Output: 2
 

// Constraints:

// 1 <= nums.length <= 104
// 0 <= nums[i] <= 1000
// It's guaranteed that you can reach nums[n - 1].



// backtracking or recursion solution

class Solution {
public:
    int helper(int idx, int jump, int n, vector<int>& nums){
        if(idx >= n-1) return jump;
        // we can either choose any values like if 3 reaches beyound n-1, we can choose 1, 2, 3

        int mini = INT_MAX;

        // we are traversing like: 3 -> 1, 2, 3
        for(int i = 1; i<= nums[idx]; i++){
            mini = min(mini, helper(idx + i, jump + 1, n, nums));
        }

        return mini;
    }

    int jump(vector<int>& nums) {
        int n = nums.size();
        return helper(0, 0, n, nums);
    }
};

// TC: o(n ^ n)


// DP better approach (TC: o(n ^ 3 log n))
class Solution {
public:
    int helper(int idx, int jump, int n, vector<int>& nums, map<pair<int, int>, int>& mpp){
        if(mpp.find({idx, jump}) != mpp.end()){
            return mpp[{idx, jump}];
        }

        if(idx >= n-1) return jump;
        // we can either choose any values like if 3 reaches beyound n-1, we can choose 1, 2, 3

        int mini = INT_MAX;

        // we are traversing like: 3 -> 1, 2, 3
        for(int i = 1; i<= nums[idx]; i++){
            mini = min(mini, helper(idx + i, jump + 1, n, nums, mpp));
        }

        mpp[{idx, jump}] = mini;
        return mini;
    }

    int jump(vector<int>& nums) {
        int n = nums.size();
        map<pair<int, int>, int> mpp;

        return helper(0, 0, n, nums, mpp);
    }
};


// greedy approach
class Solution {
public:
    int jump(vector<int>& nums) {
        int jum = 0;
        int l = 0, r = 0;
        int n = nums.size();

        // if we set r < n then when r reaches to n-1 then also this condition will true and while loop will run one more time, but we already reached the end. thats why r < n-1 stoped it immediately when it is n-1, n or n+1 position
        while(r < n-1){
            int far = 0;

            for(int i = l; i<= r; i++){
                // from ith index how far we can go
                far = max(far, i + nums[i]);
            }

            // if there is 0 in the array and no garuntee that we will reach at the end then add bellow line

            // if far is still the same or decreases not increases then we cannot reach at the end
            // if(far <= r) return -1;

            l = r + 1;
            r = far;
            jum++;
        }
        return jum;
    }
};