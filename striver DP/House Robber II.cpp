// // House Robber / Stickler Thief II
// You are a professional robber planning to rob houses along a street. Each house has a certain amount of money stashed. All houses at this place are arranged in a circle. That means the first house is the neighbor of the last one. Meanwhile, adjacent houses have a security system connected, and it will automatically contact the police if two adjacent houses were broken into on the same night.

// Given an integer array nums representing the amount of money of each house, return the maximum amount of money you can rob tonight without alerting the police.

 

// Example 1:

// Input: nums = [2,3,2]
// Output: 3
// Explanation: You cannot rob house 1 (money = 2) and then rob house 3 (money = 2), because they are adjacent houses.



// *** ceck minimum sum of non-adjacent elemnets problem first***

class Solution {
  public:
    int helper(vector<int>& arr){
        int n = arr.size();
        int prev = arr[0], prev2 = 0;
        
        for(int i = 1; i< n; i++){
            int pick = arr[i] + prev2;
            int notPick = prev;
            
            int current = max(pick, notPick);
            
            prev2 = prev;
            prev = current;
        }
        
        return prev;
    }
  
    int maxValue(vector<int>& arr) {
        int n = arr.size();
        vector<int> arr1, arr2;
        
        for(int i = 0; i< n; i++){
            if(i != 0){
                arr1.push_back(arr[i]);
            }
            
            if(i != n-1){
                arr2.push_back(arr[i]);
            }
        }
        
        int ans1 = helper(arr1);
        int ans2 = helper(arr2);
        
        return max(ans1, ans2);
    }
};

