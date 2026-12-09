/*
    You are given two strings s and sub. You are also given a 2D character array mappings where mappings[i] = [oldi, newi] indicates that you may perform the following 
    operation any number of times: Replace a character oldi of sub with newi. Each character in sub cannot be replaced more than once. Return true if it is possible to make sub
    a substring of s by replacing zero or more characters according to mappings. Otherwise, return false. A substring is a contiguous non-empty sequence of characters within a 
    string.

    Example 1:
    Input: s = "fool3e7bar", sub = "leet", mappings = [["e","3"],["t","7"],["t","8"]]
    Output: true
    Explanation: Replace the first 'e' in sub with '3' and 't' in sub with '7'. Now sub = "l3e7" is a substring of s, so we return true.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isEqual(string& window, string& sub, unordered_map<char, unordered_set<char>>& mp) {
        for (int i = 0; i < sub.size(); i++) {
            if (window[i] == sub[i])
                continue;

            auto it = mp.find(sub[i]);
            if (it == mp.end() || !it->second.count(window[i]))
                return false;
        }

        return true;
    }

    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();

        if (m > n)
            return false;

        // one old char can map to multiple new chars
        unordered_map<char, unordered_set<char>> mp;
        for (auto& v : mappings)
            mp[v[0]].insert(v[1]);

        string window = s.substr(0, m);
        if (isEqual(window, sub, mp))
            return true;

        for (int i = m; i < n; i++) {
            window.erase(window.begin());
            window += s[i];
            
            if (isEqual(window, sub, mp))
                return true;
        }

        return false;
    }
};