// Non-overlapping Intervals

// Given an array of intervals intervals where intervals[i] = [starti, endi], return the minimum number of intervals you need to remove to make the rest of the intervals non-overlapping.

// Note that intervals which only touch at a point are non-overlapping. For example, [1, 2] and [2, 3] are non-overlapping.

 

// Example 1:

// Input: intervals = [[1,2],[2,3],[3,4],[1,3]]
// Output: 1
// Explanation: [1,3] can be removed and the rest of the intervals are non-overlapping.
// Example 2:

// Input: intervals = [[1,2],[1,2],[1,2]]
// Output: 2
// Explanation: You need to remove two [1,2] to make the rest of the intervals non-overlapping.
// Example 3:

// Input: intervals = [[1,2],[2,3]]
// Output: 0
// Explanation: You don't need to remove any of the intervals since they're already non-overlapping.


class Solution {
public:
    static bool comp(vector<int>& val1, vector<int>& val2){
        return val1[1] < val2[1];
    }

    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        // sort array based on the ending time
        sort(intervals.begin(), intervals.end(), comp);

        int n = intervals.size();
        int count = 0;
        int freetime = INT_MIN;

        for(int i = 0; i< n; i++){
            if(intervals[i][0] >= freetime){
                count++;
                freetime = intervals[i][1];
            }
        }

        return n - count;
    }
};