// Group Words by Anagrams

// Given an array of strings strs, group the words that are anagrams of each other.

// An anagram is a word formed by rearranging the letters of another word using all the original letters exactly once. You may return the groups in any order.

// Example 1:
// Input: strs = ["race", "care", "acre", "bake", "beak", "keep"]

// Output: [["race", "care", "acre"], ["bake", "beak"], ["keep"]]

// Explanation:

// "race", "care", and "acre" are anagrams and can be rearranged to form each other.

// "bake" and "beak" are anagrams and form another group.

// "keep" does not have any anagrams in the list and forms its own group.

// Example 2:
// Input: strs = ["bob", "obb", "boo", "oob", "bbo"]

// Output: [["bob", "obb", "bbo"], ["boo", "oob"]]

// Explanation:

// "bob", "obb", and "bbo" are anagrams and can be rearranged to form each other.

// "boo" and "oob" are anagrams and form another group.


class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& nums) {
        int n = nums.size();
        vector<string> arr(nums.begin(), nums.end());
        vector<pair<string, string>> arr2;

        for(int i = 0; i< n; i++){
            sort(arr[i].begin(), arr[i].end());
            arr2.push_back({arr[i], nums[i]});
        }

        // sort the paired vector
        sort(arr2.begin(), arr2.end());

        string prev = "";
        vector<vector<string>> ans;

        vector<string> temp;
        for(int i = 0; i< n; i++){
            string current = arr2[i].first;
            if(prev == "" || prev == current){
                temp.push_back(arr2[i].second);
                prev = current;
            }
            else{
                ans.push_back(temp);
                prev = current;
                temp.clear();
                temp.push_back(arr2[i].second);
            }
        }
        
        if(temp.size() > 0) ans.push_back(temp);

        return ans;
    }
};



// using hashing: unordered_map: tc = o(n * mlongm), sc = o(n * k) + o(n)
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& nums) {
        unordered_map<string, vector<string>> mpp;
        int n = nums.size();

        for(int i = 0; i< n; i++){
            string temp = nums[i];
            sort(temp.begin(), temp.end());

            mpp[temp].push_back(nums[i]);
        }

        vector<vector<string>> ans;

        for(auto it : mpp){
            vector<string> temp;

            for(auto val : it.second){
                temp.push_back(val);
            }

            ans.push_back(temp);
        }

        return ans;
    }
};

