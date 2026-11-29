// Valid Parenthesis String

// Given a string s containing only three types of characters: '(', ')' and '*', return true if s is valid.

// The following rules define a valid string:

// Any left parenthesis '(' must have a corresponding right parenthesis ')'.
// Any right parenthesis ')' must have a corresponding left parenthesis '('.
// Left parenthesis '(' must go before the corresponding right parenthesis ')'.
// '*' could be treated as a single right parenthesis ')' or a single left parenthesis '(' or an empty string "".
 

// Example 1:

// Input: s = "()"
// Output: true
// Example 2:

// Input: s = "(*)"
// Output: true
// Example 3:

// Input: s = "(*))"
// Output: true
// Example 4:

// Input: s = "("
// Output: false
 

class Solution {
public:
    bool checkValidString(string s) {
        int n = s.size();
        int min = 0, max = 0;

        // if the string start with ')' that means it is invalid
        if(s[0] == ')') return false;

        for(int i = 0; i< n; i++){
            if(s[i] == '('){
                min++;
                max++;
            }
            else if(s[i] == ')'){
                min--;
                max--;
            }
            else{
                // case when we have '*'
                min--;
                max++;
            }


            // if any moment out min < 0 then reset it to 0
            if(min < 0){
                min = 0;
            }

            // if any moment out max became -ve then return false. string start with ')'
            if(max < 0) return false;
        }

        return min == 0;
    }
};