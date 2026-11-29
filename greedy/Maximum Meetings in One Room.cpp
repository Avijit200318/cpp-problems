// Maximum Meetings in One Room

// Given two arrays s[] and f[], where s[i] and f[i] denote the start time and finish time of the ith meeting, respectively. There is only one meeting room. A meeting can be scheduled only if its start time is strictly greater than the finish time of the previously selected meeting.

// Find the maximum number of meetings that can be scheduled in the room such that no two selected meetings overlap. Return the indices (1-based) of the selected meetings in sorted (increasing) order.

// Note: If multiple schedules are possible, prefer meetings with earlier finish times. If two meetings have the same finish time, prefer the meeting with the smaller index.

// Examples:

// Input: s[] = [1, 3, 0, 5, 8, 5], f[] = [2, 4, 6, 7, 9, 9] 
// Output: [1, 2, 4, 5]
// Explanation: We can attend the 1st meeting from (1 to 2), then the 2nd meeting from (3 to 4), then the 4th meeting from (5 to 7), and the last meeting we can attend is the 5th from (8 to 9). It can be shown that this is the maximum number of meetings we can attend.
// Input: s[] = [3], f[] = [7]
// Output: [1]
// Explanation: Since there is only one meeting, we can attend the meeting.


class Solution {
  public:
    static bool comp(vector<int> val1, vector<int> val2){
        return val1[1] < val2[1];
    }
    
    vector<int> maxMeetings(vector<int> &s, vector<int> &f) {
        // we can not use pair. because we just want to sort array based on endtime. but if we use pair then
        // and get some same endtimes values then it will sort based on the next value, which is wrong for this problem
        // vector<pair<int, pair<int, int>>> arr;
        // {endtime, {starttime, order}}
        int n = s.size();
        vector<vector<int>> arr(n);
        // [[start, end, order], [start, end, order]]
        
        for(int i = 0; i< n; i++){
            arr[i].push_back(s[i]);
            arr[i].push_back(f[i]);
            arr[i].push_back(i+1);
        }
        
        // we want to sort array values based on only end time. to do that comp help us
        sort(arr.begin(), arr.end(), comp);
        
        int count = 0;
        int freeTime = -1;
        vector<int> ans;
        
        for(int i = 0; i< n; i++){
            int startTime = arr[i][0];
            int endTime = arr[i][1];
            int order = arr[i][2];
            
            if(startTime > freeTime){
                count++;
                freeTime = endTime;
                ans.push_back(order);
            }
        }
        
        // we have to return the order sorted order
        sort(ans.begin(), ans.end());
        return ans;
    }
};