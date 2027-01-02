/*
    Given an alphanumeric string s, return the second largest numerical digit that appears in s, or -1 if it does not exist. An alphanumeric string is a string consisting of 
    lowercase English letters and digits.

    Example 1:
    Input: s = "dfa12321afd"
    Output: 2
    Explanation: The digits that appear in s are [1, 2, 3]. The second largest digit is 2.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int secondHighest(string s) {
        int maxi = INT_MIN;
        int secondMaxi = INT_MIN;

        for(auto i : s) {
            if(i >= 'a' && i <= 'z')
                continue;

            int num = i - '0';
            
            if(num > maxi) {
                secondMaxi = maxi;
                maxi = num;
            } else if(num > secondMaxi && num != maxi)
                secondMaxi = num;
        }

        return secondMaxi == INT_MIN ? -1 : secondMaxi;
    }
};