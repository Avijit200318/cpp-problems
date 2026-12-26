// Problem statement
// There is a frog on the '1st' step of an 'N' stairs long staircase. The frog wants to reach the 'Nth' stair. 'HEIGHT[i]' is the height of the '(i+1)th' stair.
// If Frog jumps from 'ith' to 'jth' stair, the energy lost in the jump is given by absolute value of ( HEIGHT[i-1] - HEIGHT[j-1] ). If the Frog is on 'ith' staircase,
// he can jump either to '(i+1)th' stair or to '(i+2)th' stair.
// Your task is to find the minimum total energy used by the frog to reach from '1st' stair to 'Nth' stair.

// For Example
// If the given ‘HEIGHT’ array is [10,20,30,10], 
// the answer 20 as the frog can jump from 1st stair to 2nd stair (|20-10| = 10 energy lost) and then a jump from 2nd stair to
// last stair (|10-20| = 10 energy lost). So, the total energy lost is 20.



class Solution {
  public:
    int helper(int idx, vector<int>& height){
        if(idx == 0) return 0;
        
        int left = abs(height[idx] - height[idx-1]) + helper(idx-1, height);
        int right = INT_MAX;
        
        if(idx > 1){
            right = abs(height[idx] - height[idx-2]) + helper(idx-2, height);
        }
        
        return min(left, right);
    }
    
    int minCost(vector<int>& height) {
        int n = height.size();
        
        return helper(n-1, height);
    }
};


// DP -> memorization. TC = o(n). SC = o(n) + o(n)
class Solution {
  public:
    int helper(int idx, vector<int>& height, vector<int>& dp){
        if(idx == 0) return 0;
        if(dp[idx] != -1) return dp[idx];
        
        int left = abs(height[idx] - height[idx-1]) + helper(idx-1, height, dp);
        int right = INT_MAX;
        
        if(idx > 1){
            right = abs(height[idx] - height[idx-2]) + helper(idx-2, height, dp);
        }
        
        dp[idx] = min(left, right);
        return dp[idx];
    }
    
    int minCost(vector<int>& height) {
        int n = height.size();
        vector<int> dp(n+1, -1);
        
        return helper(n-1, height, dp);
    }
};


// Tabularization method. TC = o(n). SC = o(n)

class Solution {
  public:
    int minCost(vector<int>& height) {
        int n = height.size();
        vector<int> dp(n, -1);
        dp[0] = 0;
        
        for(int i = 1; i< n; i++){
            int left = abs(height[i] - height[i-1]) + dp[i - 1];
            int right = INT_MAX;
            
            if(i > 1){
                right = abs(height[i] - height[i-2]) + dp[i - 2];
            }
            
            dp[i] = min(left, right);
        }
        
        return dp[n-1];
    }
};


// optimal soultion: TC = o(n), SC = o(1)

class Solution {
  public:
    int minCost(vector<int>& height) {
        int n = height.size();

        int prev = 0, prev2 = 0;
        
        for(int i = 1; i< n; i++){
            int left = abs(height[i] - height[i-1]) + prev;
            int right = INT_MAX;
            
            if(i > 1){
                right = abs(height[i] - height[i-2]) + prev2;
            }
            
            int curr = min(left, right);
            
            // update variables
            prev2 = prev;
            prev = curr;
        }
        
        return prev;
    }
};