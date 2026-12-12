// Increasing Triplet Subsequence

// You are given an integer array nums.

// Return true if there exists a triple of indices (i, j, k) such that i < j < k and nums[i] < nums[j] < nums[k]. If no such indices exists, return false.

 

// Example 1:

// Input: nums = [1,2,3,4,5]
// Output: true
// Explanation: Any triplet where i < j < k is valid.
// Example 2:

// Input: nums = [5,4,3,2,1]
// Output: false
// Explanation: No triplet exists.
// Example 3:

// Input: nums = [2,1,5,0,4,6]
// Output: true
// Explanation: One of the valid triplet is (1, 4, 5), because nums[1] == 1 < nums[4] == 4 < nums[5] == 6.


class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {
        // just take 2 variables and update them if both are fill and you get a third which is bigger than both of them then return true

        int first = INT_MAX;
        int second = INT_MAX;
        int n = nums.size();

        for(int i = 0; i< n; i++){
            // set >= . because if we get the same value that is stored in first then we can't assign it to second variable also.
            if(first >= nums[i]){
                first = nums[i];
            }
            else if(second >= nums[i]){
                second = nums[i];
            }
            else{
                return true;
            }
        }
        return false;
    }
};


// if we have to print the values in proper way then this bellow method

class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {
        int min_val = INT_MAX;
        int first = INT_MAX;
        int second = INT_MAX;

        for(auto val : nums){
            if(min_val >= val){
                // keep the smallest value
                min_val = val;
            }
            else if(second >= val){
                // the moment we get a bigger value than min_val. update the first and second
                first = min_val;
                second = val;
            }
            else{
                // if we get a new value which is bigger than the second. that val is the 3rd value
                return true;
            }
        }
        return false;
    }
};