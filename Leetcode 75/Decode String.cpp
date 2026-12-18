// Decode String

// Given an encoded string, return its decoded string.

// The encoding rule is: k[encoded_string], where the encoded_string inside the square brackets is being repeated exactly k times. Note that k is guaranteed to be a positive integer.

// You may assume that the input string is always valid; there are no extra white spaces, square brackets are well-formed, etc. Furthermore, you may assume that the original data does not contain any digits and that digits are only for those repeat numbers, k. For example, there will not be input like 3a or 2[4].

// The test cases are generated so that the length of the output will never exceed 105.

class Solution {
public:
    string decodeString(string s) {
        // we have to use two stack here one for int and one for string

        // we have to follow 4 cases
        // case1: if it digit then build the number
        // case2: if it '[' then store the number and current string
        // case3: if it an alphabet then add it inside the current string
        // case4: if it ']' then then use 3 things. repetation number using the number stack, current string and previous string using the string stack

        stack<int> stNum;
        stack<string> stString;

        int num = 0;
        string current = "";

        for(auto c: s){
            if(isdigit(c)){
                num = num * 10 + (c - '0');
            }
            else if(c == '['){
                stNum.push(num);
                stString.push(current);

                // reset num and current
                num = 0;
                current = "";
            }
            else if(c == ']'){
                int rep = stNum.top();
                stNum.pop();

                string prev = stString.top();
                stString.pop();

                string temp = "";
                for(int i = 0; i< rep; i++){
                    temp += current;
                }

                // repetation is done and stroed in temp. so the new current will be prev + temp
                current = prev + temp;
            }
            else{
                current += c;
            }
        }

        return current;
    }
};