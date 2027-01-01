// Painting the Walls

// You are given two 0-indexed integer arrays, cost and time, of size n representing the costs and the time taken to paint n different walls respectively. There are two painters available:

// A paid painter that paints the ith wall in time[i] units of time and takes cost[i] units of money.
// A free painter that paints any wall in 1 unit of time at a cost of 0. But the free painter can only be used if the paid painter is already occupied.
// Return the minimum amount of money required to paint the n walls.

 

// Example 1:

// Input: cost = [1,2,3,2], time = [1,2,3,2]
// Output: 3
// Explanation: The walls at index 0 and 1 will be painted by the paid painter, and it will take 3 units of time; meanwhile, the free painter will paint the walls at index 2 and 3, free of cost in 2 units of time. Thus, the total cost is 1 + 2 = 3.
// Example 2:

// Input: cost = [2,3,4,2], time = [1,1,1,1]
// Output: 4
// Explanation: The walls at index 0 and 3 will be painted by the paid painter, and it will take 2 units of time; meanwhile, the free painter will paint the walls at index 1 and 2, free of cost in 2 units of time. Thus, the total cost is 2 + 2 = 4.
 

// Constraints:

// 1 <= cost.length <= 500
// cost.length == time.length
// 1 <= cost[i] <= 106
// 1 <= time[i] <= 500


class Solution {
public:
    int helper(int idx, int remainWall, vector<int>& cost, vector<int>& time){
        // base codition
        if(remainWall <= 0) return 0;

        if(idx == 0 && remainWall == 1) return cost[0];
        // paid panter in the last wall. then we take that

        if(idx < 0) return 1e8;
        // if paid painter did't pick to color last wall then idx became -ve
        
        int notPick = helper(idx-1, remainWall, cost, time);
        int pick = cost[idx] + helper(idx-1, remainWall - 1 - time[idx], cost, time);

        return min(pick, notPick);
    }
    
    int paintWalls(vector<int>& cost, vector<int>& time) {
        // we have to keep track the paid painter which wall he paints -> using idx
        // and we need to track the remaining walls.
        // ** if the paid painter takes a wall which take time 2 to paint -> reamaning = n - 1 - 2
        // since first we will have n wall paid one take one now it became n-1. also in the mean time 2, when the paid one working free one can paint 2 more wall so = n-1-2

        int n = cost.size();

        return helper(n-1, n, cost, time);
    }
};

// memorization:
class Solution {
public:
    int helper(int idx, int remainWall, vector<int>& cost, vector<int>& time, vector<vector<int>>& dp){
        // base codition
        if(remainWall <= 0) return 0;

        if(idx == 0 && remainWall == 1) return cost[0];
        // paid panter in the last wall. then we take that

        if(idx < 0) return 1e9;
        // if paid painter did't pick to color last wall then idx became -ve

        if(dp[idx][remainWall] != -1) return dp[idx][remainWall];
        
        int notPick = helper(idx-1, remainWall, cost, time, dp);
        int pick = cost[idx] + helper(idx-1, remainWall - 1 - time[idx], cost, time, dp);

        dp[idx][remainWall] = min(pick, notPick);
        return min(pick, notPick);
    }
    
    int paintWalls(vector<int>& cost, vector<int>& time) {
        // we have to keep track the paid painter which wall he paints -> using idx
        // and we need to track the remaining walls.
        // ** if the paid painter takes a wall which take time 2 to paint -> reamaning = n - 1 - 2
        // since first we will have n wall paid one take one now it became n-1. also in the mean time 2, when the paid one working free one can paint 2 more wall so = n-1-2

        int n = cost.size();
        vector<vector<int>> dp(n, vector<int>(n+1, -1));

        return helper(n-1, n, cost, time, dp);
    }
};


// tabulation

class Solution {
public: 
    int paintWalls(vector<int>& cost, vector<int>& time) {
        // we have to keep track the paid painter which wall he paints -> using idx
        // and we need to track the remaining walls.
        // ** if the paid painter takes a wall which take time 2 to paint -> reamaning = n - 1 - 2
        // since first we will have n wall paid one take one now it became n-1. also in the mean time 2, when the paid one working free one can paint 2 more wall so = n-1-2

        int n = cost.size();
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        // idx -ve  then bigger value we will return. since the index goes till -ve we have to increate the dp rows

        // remainWall goes from 1 becasue if it 0 then the cost also 0
        for(int remainWall = 1; remainWall<= n; remainWall++){
            dp[0][remainWall] = 1e9;
        }

        for(int i = 1; i<= n; i++){
            int idx = i-1;
            // we need actual index value for cost
            for(int remainWall = 1; remainWall <= n; remainWall++){
                int notPick = dp[i-1][remainWall];
                
                int nextRemain = max(0, remainWall - 1 - time[idx]);
                int pick = cost[idx] + dp[i-1][nextRemain];

                dp[i][remainWall] = min(pick, notPick);
            }
        }

        return dp[n][n];
    }
};


// more optimize
class Solution {
public: 
    int paintWalls(vector<int>& cost, vector<int>& time) {
        // we have to keep track the paid painter which wall he paints -> using idx
        // and we need to track the remaining walls.
        // ** if the paid painter takes a wall which take time 2 to paint -> reamaning = n - 1 - 2
        // since first we will have n wall paid one take one now it became n-1. also in the mean time 2, when the paid one working free one can paint 2 more wall so = n-1-2

        int n = cost.size();
        vector<int> prev(n+1, 0);
        vector<int> current(n+1, 0);
        // idx -ve  then bigger value we will return. since the index goes till -ve we have to increate the dp rows

        // remainWall goes from 1 becasue if it 0 then the cost also 0
        for(int remainWall = 1; remainWall<= n; remainWall++){
            prev[remainWall] = 1e9;
        }

        for(int i = 1; i<= n; i++){
            int idx = i-1;
            // we need actual index value for cost
            for(int remainWall = 1; remainWall <= n; remainWall++){
                int notPick = prev[remainWall];
                
                int nextRemain = max(0, remainWall - 1 - time[idx]);
                int pick = cost[idx] + prev[nextRemain];

                current[remainWall] = min(pick, notPick);
            }
            prev = current;
        }

        return prev[n];
    }
};