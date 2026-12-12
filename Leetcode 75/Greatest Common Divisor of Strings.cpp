// Greatest Common Divisor of Strings

// For two strings s and t, we say "t divides s" if and only if s = t + t + t + ... + t + t (i.e., t is concatenated with itself one or more times).

// Given two strings str1 and str2, return the largest string x such that x divides both str1 and str2.

 

// Example 1:

// Input: str1 = "ABCABC", str2 = "ABC"

// Output: "ABC"

// Example 2:

// Input: str1 = "ABABAB", str2 = "ABAB"

// Output: "AB"

// Example 3:

// Input: str1 = "LEET", str2 = "CODE"

// Output: ""

// Example 4:

// Input: str1 = "AAAAAB", str2 = "AAA"

// Output: ""​​​​​​​

 

// Constraints:

// 1 <= str1.length, str2.length <= 1000
// str1 and str2 consist of English uppercase letters.

class Solution {
public:
    bool isDivisor(int l, int n, int m, string str1, string str2){
        // if we can't create the string using l size sub string then return false
        // there is some remaining string char that we can't complete
        if(n % l != 0 or m % l != 0){
            return false;
        }

        // if possible to create both string then find how many times we need to add
        int frac1 = n / l;
        int frac2 = m / l;

        // substring that we need to add 'frac' number of times
        string subs1 = str1.substr(0, l);

        // re create the substring
        string s1 = "";
        string s2 = "";

        for(int i = 0; i< frac1; i++){
            s1 += subs1;
        }

        for(int i = 0; i< frac2; i++){
            s2 += subs1;
        }

        if(s1 == str1 && s2 == str2) return true;
        return false;
    }

    string gcdOfStrings(string str1, string str2) {
        int n = str1.size();
        int m = str2.size();

        if(n == m && str1 != str2){
            return "";
        }

        // they say we have to find the largest string. we can go for greedy method
        // the maximum length of the string be -> min(n, m)
        // so the size of the divisor will be in between [0, min(n, m)]

        for(int i = min(n, m); i>= 1; i--){
            if(isDivisor(i, n, m, str1, str2)){
                // substr(index, char count)
                return str1.substr(0, i);
                // we can return any string. because if isDivisor true means they are same
            }
        }
        return "";
    }
};