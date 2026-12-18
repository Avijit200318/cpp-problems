// Equal Row and Column Pairs

// Given a 0-indexed n x n integer matrix grid, return the number of pairs (ri, cj) such that row ri and column cj are equal.

// A row and column pair is considered equal if they contain the same elements in the same order (i.e., an equal array).

 

// Example 1:


// Input: grid = [[3,2,1],[1,7,6],[2,7,7]]
// Output: 1
// Explanation: There is 1 equal row and column pair:
// - (Row 2, Column 1): [2,7,7]
// Example 2:


// Input: grid = [[3,1,2,2],[1,4,4,5],[2,4,2,2],[2,4,2,2]]
// Output: 3
// Explanation: There are 3 equal row and column pairs:
// - (Row 0, Column 0): [3,1,2,2]
// - (Row 2, Column 2): [2,4,2,2]
// - (Row 3, Column 2): [2,4,2,2]
 

class Solution {
public:
    int equalPairs(vector<vector<int>>& grid) {
        vector<vector<int>> temp(grid.begin(), grid.end());

        int n = grid.size();
        
        // inverse the matrix then check each row
        for(int i = 0; i< n-1; i++){
            for(int j = i+1; j< n;  j++){
                if(i != j){
                    swap(temp[i][j], temp[j][i]);
                }
            }
        }

        int cnt = 0;

        for(int i = 0; i< n; i++){
            for(int j = 0; j< n; j++){
                if(grid[i] == temp[j]){
                    cnt++;
                }
            }
        }

        return cnt;
    }
};

// TC: o(n^3)


// using hashing
class Solution {
public:
    int equalPairs(vector<vector<int>>& grid) {
        int n = grid.size();
        unordered_map<string, int> mpp;

        for(int i = 0; i< n; i++){
            string s = "";
            for(int j = 0; j< n; j++){
                s += to_string(grid[i][j]);
                s += "*";
            }

            mpp[s]++;
        }

        int count = 0;

        for(int i = 0; i< n; i++){
            string s = "";
            for(int j = 0; j< n; j++){
                s += to_string(grid[j][i]);
                s += "*";
            }

            count += mpp[s];
        }

        return count;
    }
};