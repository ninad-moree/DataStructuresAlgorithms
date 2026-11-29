/*
    You are given an integer array nums. An integer in nums is a Mirror Exception if reversing its digits (ignoring leading zeros) produces an integer that is not in nums.
    Return the value of the Mirror Exception, or -1 if none exists. It is guaranteed that at most one distinct value in nums is a Mirror Exception, even if it appears multiple 
    times.

    Example 1:
    Input: nums = [19,18,18,18,91]
    Output: 18
    Explanation: The distinct integers in nums are 18, 19, and 91. The reverse of 19 is 91, which is present in nums. The reverse of 91 is 19, which is present in nums.
    The reverse of 18 is 81, which is not present in nums. Therefore, 18 is the Mirror Exception.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        unordered_map<int, int> mp;
        for(auto i : nums)
            mp[i]++;

        int ans = -1;

        for(auto i : nums) {
            string str = to_string(i);
            reverse(str.begin(), str.end());

            int rev = stoi(str);

            if(mp.find(rev) == mp.end()) {
                ans = i;
                break;
            }
        }

        return ans;
    }
};