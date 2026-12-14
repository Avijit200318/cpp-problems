// Determine if Two Strings Are Close

// Two strings are considered close if you can attain one from the other using the following operations:

// Operation 1: Swap any two existing characters.
// For example, abcde -> aecdb
// Operation 2: Transform every occurrence of one existing character into another existing character, and do the same with the other character.
// For example, aacabb -> bbcbaa (all a's turn into b's, and all b's turn into a's)
// You can use the operations on either string as many times as necessary.

// Given two strings, word1 and word2, return true if word1 and word2 are close, and false otherwise.

 

// Example 1:

// Input: word1 = "abc", word2 = "bca"
// Output: true
// Explanation: You can attain word2 from word1 in 2 operations.
// Apply Operation 1: "abc" -> "acb"
// Apply Operation 1: "acb" -> "bca"
// Example 2:

// Input: word1 = "a", word2 = "aa"
// Output: false
// Explanation: It is impossible to attain word2 from word1, or vice versa, in any number of operations.
// Example 3:

// Input: word1 = "cabbba", word2 = "abbccc"
// Output: true
// Explanation: You can attain word2 from word1 in 3 operations.
// Apply Operation 1: "cabbba" -> "caabbb"
// Apply Operation 2: "caabbb" -> "baaccc"
// Apply Operation 2: "baaccc" -> "abbccc"
 

class Solution {
public:
    bool closeStrings(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();

        if(n != m) return false;

        vector<int> hash1(26, 0), hash2(26, 0);
        unordered_set<char> st1, st2;

        for(int i = 0; i< n; i++){
            hash1[word1[i] - 'a']++;
            hash2[word2[i] - 'a']++;

            st1.insert(word1[i]);
            st2.insert(word2[i]);
        }

        // two string will contain same charcteres if they are close
        if(st1 != st2) return false;


        // next check we will sort all the frequencies and check are they equal
        sort(hash1.begin(), hash1.end());
        sort(hash2.begin(), hash2.end());

        if(hash1 == hash2) return true;
        return false;
    }
};