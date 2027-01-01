// Longest Common Subsequence

// Given two strings s1 and s2, return the length of their longest common subsequence (LCS). If there is no common subsequence, return 0.

// A subsequence is a sequence that can be derived from the given string by deleting some or no elements without changing the order of the remaining elements. For example, "ABE" is a subsequence of "ABCDE".

// Examples:

// Input: s1 = "ABCDGH", s2 = "AEDFHR"
// Output: 3
// Explanation: The longest common subsequence of "ABCDGH" and "AEDFHR" is "ADH", which has a length of 3.
// Input: s1 = "ABC", s2 = "AC"
// Output: 2
// Explanation: The longest common subsequence of "ABC" and "AC" is "AC", which has a length of 2.
// Input: s1 = "XYZW", s2 = "XYWZ"
// Output: 3
// Explanation: The longest common subsequences of "XYZW" and "XYWZ" are "XYZ" and "XYW", both of length 3.


class Solution {
  public:
    int helper(int idx1, int idx2, string& s1, string& s2){
        if(idx1 < 0 || idx2 < 0) return 0;
        
        if(s1[idx1] == s2[idx2]){
            return 1 + helper(idx1-1, idx2-1, s1, s2);
        }
        
        return max(helper(idx1-1, idx2, s1, s2), helper(idx1, idx2-1, s1, s2));
    }
  
    int lcs(string &s1, string &s2) {
        int n = s1.size();
        int m = s2.size();
        
        return helper(n-1, m-1, s1, s2);
    }
};

// memorization: tc = o(n * m), sc = o(n * m) + o(n + m)
class Solution {
  public:
    int helper(int idx1, int idx2, string& s1, string& s2, vector<vector<int>>& dp){
        if(idx1 < 0 || idx2 < 0) return 0;
        
        if(s1[idx1] == s2[idx2]){
            return 1 + helper(idx1-1, idx2-1, s1, s2, dp);
        }
        
        if(dp[idx1][idx2] != -1) return dp[idx1][idx2];
        
        dp[idx1][idx2] = max(helper(idx1-1, idx2, s1, s2, dp), helper(idx1, idx2-1, s1, s2, dp));
        return dp[idx1][idx2];
    }
  
    int lcs(string &s1, string &s2) {
        int n = s1.size();
        int m = s2.size();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        
        return helper(n-1, m-1, s1, s2, dp);
    }
};


// tabulation: tc = o(n * m), sc = o(n * m)
class Solution {
  public:
    int lcs(string &s1, string &s2) {
        int n = s1.size();
        int m = s2.size();
        vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
        
        for(int i = 1; i<= n; i++){
            for(int j = 1; j<= m; j++){
                // actual index will be idx-1. because to add -ve base codition we added an extra row and col to tabulation
                if(s1[i-1] == s2[j-1]){
                    dp[i][j] = 1 + dp[i-1][j-1];
                }
                else{
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        
        return dp[n][m];
    }
};


// space optimization: sc = o(m)
class Solution {
  public:
    int lcs(string &s1, string &s2) {
        int n = s1.size();
        int m = s2.size();
        vector<int> prev(m+1, 0);
        vector<int> current(m+1, 0);
        
        for(int i = 1; i<= n; i++){
            for(int j = 1; j<= m; j++){
                // actual index will be idx-1. because to add -ve base codition we added an extra row and col to tabulation
                if(s1[i-1] == s2[j-1]){
                    current[j] = 1 + prev[j-1];
                }
                else{
                    current[j] = max(prev[j], current[j-1]);
                }
            }
            prev = current;
        }
        
        return current[m];
    }
};
