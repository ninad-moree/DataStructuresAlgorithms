/*
    Given a string s and an array of strings words, determine whether s is a prefix string of words. A string s is a prefix string of words if s can be made by concatenating 
    the first k strings in words for some positive k no larger than words.length. Return true if s is a prefix string of words, or false otherwise.

    Example 1:
    Input: s = "iloveleetcode", words = ["i","love","leetcode","apples"]
    Output: true
    Explanation: s can be made by concatenating "i", "love", and "leetcode" together.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;

        for(auto w : words) {
            for(auto j : w) {
                if(i < s.size() && s[i] == j)
                    i++;
                else
                    return false;
            }

            if(i == s.size())
                return true;
        }

        return false;
    }
};