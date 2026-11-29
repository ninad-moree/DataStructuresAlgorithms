/*
    You are given a string s consisting of '(' and ')', and an integer k. A string is k-balanced if it is exactly k consecutive '(' followed by k consecutive ')', i.e., 
    '(' * k + ')' * k. For example, if k = 3, k-balanced is "((()))". You must repeatedly remove all non-overlapping k-balanced substrings from s, and then join the remaining 
    parts. Continue this process until no k-balanced substring exists. Return the final string after all possible removals.

    ​​​​​​​Example 1:
    Input:  s = "(())", k = 1
    Output: ""
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    string removeSubstring(string s, int k) {
        stack<pair<char, int>> st; // {char, cnt}

        for(auto i : s) {
            if(!st.empty() && st.top().first == i)
                st.top().second++;
            else
                st.push({i, 1});

            if(i == ')' && st.top().second == k) {
                char ch = st.top().first;
                int cnt = st.top().second;
                st.pop();

                if(!st.empty() && st.top().first == '(' && st.top().second >= k) {
                    st.top().second -=k;
                    if(st.top().second == 0)
                        st.pop();
                } else
                    st.push({ch, cnt});
            }
        }

        vector<pair<char, int>> arr;
        string ans;

        while(!st.empty()) {
            arr.push_back(st.top());
            st.pop();
        }

        for(int i=arr.size() - 1; i>=0; i--) {
            char ch = arr[i].first;
            int cnt = arr[i].second;

            ans.append(cnt, ch);
        }

        return ans;
    }
};