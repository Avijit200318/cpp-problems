// Product of Array Except Self

// Given an integer array nums, return an array answer such that answer[i] is equal to the product of all the elements of nums except nums[i].

// The product of any prefix or suffix of nums is guaranteed to fit in a 32-bit integer.

// You must write an algorithm that runs in O(n) time and without using the division operation.

 

// Example 1:

// Input: nums = [1,2,3,4]
// Output: [24,12,8,6]
// Example 2:

// Input: nums = [-1,1,0,-3,3]
// Output: [0,0,9,0,0]


// ***Neetcode solution***
// for index 'i' we need to multipley the prefixMul[i-1] and postfixMul[i+1]
// that will be our ans. but in edge cases like the begining or end we don't have left or right so assume them '1'

class Solution {
  public:
    vector<int> productExceptSelf(vector<int>& arr) {
        int n = arr.size();
        vector<int> prefixMul(n), postfixMul(n);
        
        int mul = 1;
        int rmul = 1;
        
        for(int i = 0; i< n; i++){
            mul = mul * arr[i];
            rmul = rmul * arr[n-1-i];
            prefixMul[i] = mul;
            postfixMul[n-1-i] = rmul;
        }
        
        vector<int> ans;
        for(int i = 0; i< n; i++){
            int leftSide = i == 0? 1 : prefixMul[i-1];
            int rightSide = i == n-1? 1 : postfixMul[i+1];
            
            ans.push_back(leftSide * rightSide);
        }
        return ans;
    }
};


// more optimal solution
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> arr(n);
        int mul = 1;


        // left side prefix traverse
        for(int i = 0; i< n; i++){
            if(i == 0){
                arr[i] = mul;
            }
            else{
                mul = mul * nums[i-1];
                arr[i] = mul;
            }
        }

        mul = 1;
        // right side prefix traverse
        for(int i = n-1; i>= 0; i--){
            if(i == n-1){
                arr[i] *= mul;
            }
            else{
                mul = mul * nums[i+1];
                arr[i] *= mul;
            }
        }
        return arr;
    }
};