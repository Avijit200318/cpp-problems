// Longest Subarray of 1's After Deleting One Element

// You are given a binary array nums, you should delete one element from it.

// Return the size of the longest non-empty subarray containing only 1's in the resulting array. Return 0 if there is no such subarray.

 

// Example 1:

// Input: nums = [1,1,0,1]
// Output: 3
// Explanation: After deleting the number in position 2, [1,1,1] contains 3 numbers with value of 1's.
// Example 2:

// Input: nums = [0,1,1,1,0,1,1,0,1]
// Output: 5
// Explanation: After deleting the number in position 4, [0,1,1,1,1,1,0,1] longest subarray with value of 1's is [1,1,1,1,1].
// Example 3:

// Input: nums = [1,1,1]
// Output: 2
// Explanation: You must delete one element.


class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> hash(2, 0);
        int left = 0, maxVal = 0;

        for(int right = 0; right< n; right++){
            hash[nums[right]]++;;

            while(hash[0] > 1){
                hash[nums[left]]--;
                left++;
            }

            maxVal = max(maxVal, right - left + 1);
        }

        return maxVal-1;

        // one value will always deleted so we need to reduce one value
    }
};