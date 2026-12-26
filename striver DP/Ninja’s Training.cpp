// Geek's Training

// Geek is attending a training program for n days. Each day he must perform exactly one of three activities: Running, Fighting, or Learning. Each activity earns a certain number of merit points, which can differ from day to day.
// To improve all his skills, Geek cannot perform the same activity on two consecutive days.
// Given a 2D matrix mat[][], where for the i-th day:

// mat[i][0] is the merit points for Running
// mat[i][1] is the merit points for Fighting
// mat[i][2] is the merit points for Learning
// Return the maximum total merit points Geek can earn over the n days.

// Example:

// Input: mat[][] = [[8, 7, 1], [9, 2, 1]]
// Output: 16
// Explanation: Picking the best activity on day 1 (Running, 8) blocks Running on day 2,
// so the best he could then get is Fighting (2), giving 10.
// Instead, Geek does Fighting on day 1 (7) and Running on day 2 (9), giving 7 + 9 = 16.
// Input: mat[][] = [[2, 5, 3], [6, 4, 1], [3, 7, 2], [4, 4, 9]]
// Output: 27
// Explanation: One optimal plan is Fighting (5), Running (6), Fighting (7), Learning (9).
// No activity repeats on consecutive days, and the total is 5 + 6 + 7 + 9 = 27.
// Input: mat[][]= [[4, 2, 6]]
// Output: 6
// Explanation: With only one day there is no consecutive-day restriction, so Geek simply picks the best activity, Learning, and earns 6 points.


class Solution {
  public:
    int helper(int idx, int last, vector<vector<int>>& task){
        if(idx == 0){
            int maxVal = 0;
            for(int i = 0; i< 3; i++){
                if(i != last){
                    maxVal = max(maxVal, task[0][i]);
                }
            }
            return maxVal;
        }
        
        int maxVal = 0;
        
        for(int i = 0; i< 3; i++){
            if(i != last){
                int points = task[idx][i] + helper(idx-1, i, task);
                maxVal = max(maxVal, points);
            }
        }
        
        return maxVal;
    }
    
    int maximumPoints(vector<vector<int>>& mat) {
        int n = mat.size();
        
        return helper(n-1, 3, mat);
    }
};



// Memorization: TC = o(n * 3), SC = o(n) + o(n * 4)
class Solution {
  public:
    int helper(int idx, int last, vector<vector<int>>& task, vector<vector<int>>& dp){
        if(idx == 0){
            int maxVal = 0;
            for(int i = 0; i< 3; i++){
                if(i != last){
                    maxVal = max(maxVal, task[0][i]);
                }
            }
            return maxVal;
        }
        
        if(dp[idx][last] != -1){
            return dp[idx][last];
        }
        
        int maxVal = 0;
        
        for(int i = 0; i< 3; i++){
            if(i != last){
                int points = task[idx][i] + helper(idx-1, i, task, dp);
                maxVal = max(maxVal, points);
            }
        }
        
        dp[idx][last] = maxVal;
        return maxVal;
    }
    
    int maximumPoints(vector<vector<int>>& mat) {
        int n = mat.size();
        vector<vector<int>> dp(n, vector<int>(4, -1));
        
        return helper(n-1, 3, mat, dp);
    }
};


// Tabulation: TC = o(n * 3), SC = o(n * 4)

class Solution {
  public:
    int maximumPoints(vector<vector<int>>& mat) {
        int n = mat.size();
        vector<vector<int>> dp(n, vector<int>(4, 0));
        
        dp[0][0] = max(mat[0][1], mat[0][2]);
        dp[0][1] = max(mat[0][0], mat[0][2]);
        dp[0][2] = max(mat[0][1], mat[0][0]);
        dp[0][3] = max(mat[0][1], max(mat[0][0], mat[0][2]));
        
        for(int idx = 1; idx< n; idx++){
            for(int last = 0; last < 4; last++){
                int maxi = 0;
                for(int task = 0; task< 3; task++){
                    if(task != last){
                        // points -> that (day, task). last is the current task
                        int points = mat[idx][task] + dp[idx-1][task];
                        maxi = max(maxi, points);
                    }
                }
                
                dp[idx][last] = maxi;
            }
        }
        
        return dp[n-1][3];
    }
};

// more optimized way: SC = o(4)

class Solution {
  public:
    int maximumPoints(vector<vector<int>>& mat) {
        int n = mat.size();
        vector<int> prev(4, 0);
        // since we need only one row which have 4 task
        
        prev[0] = max(mat[0][1], mat[0][2]);
        prev[1] = max(mat[0][0], mat[0][2]);
        prev[2] = max(mat[0][1], mat[0][0]);
        prev[3] = max(mat[0][1], max(mat[0][0], mat[0][2]));
        
        for(int idx = 1; idx< n; idx++){
            // for each day we have 
            vector<int> temp(4, 0);
            for(int last = 0; last < 4; last++){
                int maxi = 0;
                for(int task = 0; task< 3; task++){
                    if(task != last){
                        // points -> that (day, task). last is the current task
                        int points = mat[idx][task] + prev[task];
                        maxi = max(maxi, points);
                    }
                }
                
                temp[last] = maxi;
            }
            
            prev = temp;
        }
        
        return prev[3];
    }
};