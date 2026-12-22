/*
    You are given a string s consisting of lowercase English letters, and an integer k. Your task is to delete some (possibly none) of the characters in the string so that the 
    number of distinct characters in the resulting string is at most k. Return the minimum number of deletions required to achieve this.

    Example 1:
    Input: s = "abc", k = 2
    Output: 1
    Explanation: s has three distinct characters: 'a', 'b' and 'c', each with a frequency of 1. Since we can have at most k = 2 distinct characters, remove all occurrences of 
    any one character from the string. For example, removing all occurrences of 'c' results in at most k distinct characters. Thus, the answer is 1.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26);

        for(auto i : s)
            freq[i - 'a']++;

        vector<int> cnt;

        for(auto i : freq) {
            if(i > 0)
                cnt.push_back(i);
        }

        sort(cnt.begin(), cnt.end());

        int n = cnt.size();
        int d = n - k;

        if(d <= 0)
            return 0;

        int i = 0;
        int ans = 0;

        while(d--) {
            ans += cnt[i];
            i++;
        }

        return ans;
    }
};