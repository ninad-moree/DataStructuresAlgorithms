/*
    You are given a string s consisting of lowercase English letters. You must repeatedly perform the following operation while the string s has at least two consecutive 
    characters: Remove the leftmost pair of adjacent characters in the string that are consecutive in the alphabet, in either order (e.g., 'a' and 'b', or 'b' and 'a'). Shift 
    the remaining characters to the left to fill the gap. Return the resulting string after no more operations can be performed. Note: Consider the alphabet as circular, thus 
    'a' and 'z' are consecutive.

    Example 1:
    Input: s = "abc"
    Output: "c"
    Explanation: Remove "ab" from the string, leaving "c" as the remaining string. No further operations are possible. The resulting string after all possible removals is "c".
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    string resultingString(string s) {
        stack<char> st;
        st.push(s[0]);
        int i = 1;

        while(i < s.size()) {
            if(!st.empty()) {
                int c1 = st.top() - 'a';
                int c2 = s[i] - 'a';

                if(abs(c1 - c2) == 1 || (c1 == 0 && c2 == 25) || (c1 == 25 && c2 == 0))
                    st.pop();
                else
                    st.push(s[i]);
            } else 
                st.push(s[i]);

            i++;
        }

        string ans = "";
        while(!st.empty()) {
            ans += st.top();
            st.pop();
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }
};