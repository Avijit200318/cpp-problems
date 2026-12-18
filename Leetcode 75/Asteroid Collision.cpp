// Asteroid Collision

// We are given an array asteroids of integers representing asteroids in a row. The indices of the asteroid in the array represent their relative position in space.

// For each asteroid, the absolute value represents its size, and the sign represents its direction (positive meaning right, negative meaning left). Each asteroid moves at the same speed.

// Find out the state of the asteroids after all collisions. If two asteroids meet, the smaller one will explode. If both are the same size, both will explode. Two asteroids moving in the same direction will never meet.

 

// Example 1:

// Input: asteroids = [5,10,-5]
// Output: [5,10]
// Explanation: The 10 and -5 collide resulting in 10. The 5 and 10 never collide.
// Example 2:

// Input: asteroids = [8,-8]
// Output: []
// Explanation: The 8 and -8 collide exploding each other.
// Example 3:

// Input: asteroids = [10,2,-5]
// Output: [10]
// Explanation: The 2 and -5 collide resulting in -5. The 10 and -5 collide resulting in 10.
// Example 4:

// Input: asteroids = [3,5,-6,2,-1,4]​​​​​​​
// Output: [-6,2,4]
// Explanation: The asteroid -6 makes the asteroid 3 and 5 explode, and then continues going left. On the other side, the asteroid 2 destroys -1. Since 2 and 4 are both moving right, they never collide.


class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        int n = asteroids.size();
        stack<int> st;

        // - ve <-
        // + ve ->
        // if stack have -ve then at top we don't have to do anything just add elements
        // top value is +ve and new element is -ve check conditions


        for(int i = 0; i < n; i++){
            if(asteroids[i] >= 0){
                st.push(asteroids[i]);
            }
            else{
                bool alive = true;

                while(!st.empty() && st.top() > 0){
                    // it top value is less then astroid will alive and pop element from stack
                    if(st.top() < abs(asteroids[i])){
                        st.pop();
                    }
                    // if they equal pop from stack and astroid destory
                    else if(st.top() == abs(asteroids[i])){
                        st.pop();
                        alive = false;
                        break;
                    }
                    // just destory asteroids if the stack value is greater
                    else{
                        alive = false;
                        break;
                    }
                }

                if(alive){
                    st.push(asteroids[i]);
                }
            }
        }

        vector<int> ans;

        while(!st.empty()){
            ans.push_back(st.top());
            st.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};